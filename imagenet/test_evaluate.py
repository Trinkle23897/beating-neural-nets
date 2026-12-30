"""Run with python -m unittest imagenet.test_evaluate from the repository root."""

import csv
import subprocess
import sys
import unittest
from argparse import Namespace
from pathlib import Path
from tempfile import TemporaryDirectory
from unittest.mock import patch

import torch

from imagenet import evaluate


class Devices(unittest.TestCase):
    def setUp(self):
        self.cuda = self.enterContext(patch.object(torch.cuda, "is_available"))
        self.mps = self.enterContext(patch.object(torch.backends.mps, "is_available"))
        self.cuda.return_value = self.mps.return_value = False

    def select(self, requested="auto", model="6.3"):
        return evaluate.select_device(torch, model, requested).type

    def test_auto_prefers_cuda_then_mps_then_cpu(self):
        self.cuda.return_value = self.mps.return_value = True
        self.assertEqual(self.select(), "cuda")
        self.cuda.return_value = False
        self.assertEqual(self.select(), "mps")
        self.mps.return_value = False
        self.assertEqual(self.select(), "cpu")

    def test_explicit_device_overrides_auto(self):
        self.cuda.return_value = self.mps.return_value = True
        for name in ("cuda", "mps", "cpu"):
            with self.subTest(name=name):
                self.assertEqual(self.select(name), name)

    def test_unavailable_explicit_device_fails(self):
        for name in ("cuda", "mps"):
            with self.subTest(name=name), self.assertRaisesRegex(ValueError, name):
                self.select(name)

    def test_other_models_still_require_cuda(self):
        self.mps.return_value = True
        for model in ("6.2", "alexnet", "resnet18"):
            with self.subTest(model=model):
                self.cuda.return_value = False
                with self.assertRaisesRegex(ValueError, "requires CUDA"):
                    self.select(model=model)
                self.cuda.return_value = True
                self.assertEqual(self.select(model=model), "cuda")
                for name in ("cpu", "mps"):
                    with self.assertRaisesRegex(ValueError, "requires CUDA"):
                        self.select(name, model)

    def test_timing_waits_for_the_selected_device(self):
        with patch.object(torch.cuda, "synchronize") as cuda, patch.object(
            torch.mps, "synchronize"
        ) as mps:
            evaluate.synchronize(torch, torch.device("cpu"))
            cuda.assert_not_called()
            mps.assert_not_called()
            evaluate.synchronize(torch, torch.device("mps"))
            mps.assert_called_once_with()
            cuda.assert_not_called()
            evaluate.synchronize(torch, torch.device("cuda"))
            cuda.assert_called_once_with()
            mps.assert_called_once_with()


class Inference(unittest.TestCase):
    def test_local_heuristic_uses_the_selected_device(self):
        with TemporaryDirectory() as directory:
            folder = Path(directory)
            (folder / "model.py").write_text(
                "def load(directory, device=None):\n"
                "    assert device.type == 'cpu'\n"
                "    return lambda rgb: [5, 4, 3, 2, 1]\n"
            )
            args = Namespace(model="6.3", weights=folder)
            predict = evaluate.load(args, torch, None, torch.device("cpu"))
            self.assertEqual(predict(None), [5, 4, 3, 2, 1])

    def test_cpu_photo(self):
        root = evaluate.ROOT
        with (root / "6.3/model/data.pt").open("rb") as f:
            if f.read(7) == b"version":
                self.skipTest("Run git lfs pull -I imagenet/6.3/model/data.pt")
        photo = root.parent / "cifar100/no-imports/results/example.png"
        output = subprocess.check_output(
            [sys.executable, root / "evaluate.py", "6.3", photo, "--device", "cpu"],
            text=True,
        )
        with (root / "6.3/evaluation/classes.csv").open() as f:
            labels = {r["class_id"]: r["wnid"] for r in csv.DictReader(f)}
        rows = output.splitlines()
        self.assertEqual(len(rows), 5)
        self.assertEqual(len(set(rows)), 5)
        for row in rows:
            index, wnid = row.split()
            self.assertEqual(labels[index], wnid)


if __name__ == "__main__":
    unittest.main()
