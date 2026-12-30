"""Run with python -m unittest imagenet.test_evaluate from the repository root."""

import csv
import subprocess
import sys
import unittest
from argparse import Namespace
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

    def test_62_still_requires_cuda(self):
        with self.assertRaisesRegex(ValueError, "CUDA and Triton"):
            self.select(model="6.2")
        self.cuda.return_value = True
        self.assertEqual(self.select(model="6.2"), "cuda")
        with self.assertRaisesRegex(ValueError, "CUDA and Triton"):
            self.select("cpu", "6.2")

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
    @torch.inference_mode()
    def test_torchvision_cpu(self):
        import numpy as np
        from PIL import Image
        from torchvision import models

        # Exercise both transforms and networks without downloading V1 weights.
        rgb = np.zeros((224, 224, 3), dtype=np.uint8)
        for name in ("alexnet", "resnet18"):
            net = getattr(models, name)(weights=None)
            with self.subTest(name=name), patch.object(models, name, return_value=net):
                args = Namespace(model=name, weights=None)
                predict = evaluate.load(args, torch, Image, torch.device("cpu"))
                ids = predict(rgb)
                self.assertEqual(len(ids), 5)
                self.assertEqual(len(set(ids)), 5)
                self.assertTrue(all(0 <= i < 1000 for i in ids))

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
