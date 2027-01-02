(() => {
  // Both tables use the post ID. Use the authors’ own clips where available, otherwise embed the post.
  const clips = {
    '2139027196782244342': { thumb: '2139026821681491968/img/ALkP-vkC77R7dLqZ.jpg',
      src: 'https://jiahuilei.com/blog/heuristic-mimic/v0.8-115-indoor.hevc.mp4',
      altSrc: 'https://jiahuilei.com/blog/heuristic-mimic/v0.8-115-indoor.av1.mp4' },
    '2138962703473344747': { thumb: '2138961963476721664/img/-tb_t3lZIGIQNE32.jpg',
      gif: 'https://raw.githubusercontent.com/Ytydt-Reuz/heuristic-learning-s10piper/71750141d71f65c1417335d97cf8d5ebb892d70f/docs/figures/ramp.gif',
      src: 'https://raw.githubusercontent.com/Ytydt-Reuz/heuristic-learning-s10piper/71750141d71f65c1417335d97cf8d5ebb892d70f/docs/figures/paired.mp4' },
    '2138860326074659049': { thumb: '2138860274518228992/img/kPD4rszo3KDPPRbc.jpg',
      src: 'https://raw.githubusercontent.com/KleinYuan/micorduck-hl/8f5670ec397167060370f7ee9e97111a4f7ff876/media/trial15.mp4' },
    // X only serves this hardware video on its site. The repository video is simulation.
    '2138803604438077873': { thumb: '2138803352515551232/img/COCiaAslu1YhxfKJ.jpg', external: true },
    '2138666568511082513': { thumb: '2138665204062007296/img/ILlMF2t9xUY42dB_.jpg' },
    '2138636473536799052': { thumb: '2138628661008068608/img/bNz_c0xLnIoqzdbJ.jpg',
      src: 'https://raw.githubusercontent.com/sunyuan1111/go2-hl/c900d51a3d4314f53b402c1e0dc22e63c82f83ac/media/real_lidar_avoidance.mp4' },
    '2138238232618054138': { thumb: '2138238055375101952/img/1CELJsf8Ck9um3Mr.jpg',
      src: 'https://raw.githubusercontent.com/Huy-Quang-Dao/codeTrack/d8d49ca71bb942029c98166ef3deeb31d15816c5/media/sim_vs_real.mp4' },
    '2138220935148909004': { thumb: '2138220045121843200/img/lEF_QzSu7qL7yX4j.jpg',
      gif: 'https://raw.githubusercontent.com/MineSunshineone/elf3-heuristic-learning/faccdd84fc9f02d219c40d15a6d1533c262bc2fa/media/hardware.gif',
      src: 'https://raw.githubusercontent.com/MineSunshineone/elf3-heuristic-learning/faccdd84fc9f02d219c40d15a6d1533c262bc2fa/media/hardware.mp4' },
    '2138861594537034179': { poster: 'https://raw.githubusercontent.com/AidenNovak/open-heuristic-lab/ef036c1f7aaf6499c2457ea43bdaf4d26270d0fa/videos/04_pa_v9_10trials_tricam_horizontal.jpg',
      src: 'https://raw.githubusercontent.com/AidenNovak/open-heuristic-lab/ef036c1f7aaf6499c2457ea43bdaf4d26270d0fa/videos/04_pa_v9_10trials_tricam_horizontal.mp4' },
    '2138681036074779055': { thumb: '2138679604357505024/img/5fhkJjVM4Tqmd_BB.jpg',
      src: 'https://huggingface.co/datasets/glowingspirits/OpenETA-RL-Trajectories/resolve/04104e2bc368cd9dddfef64c30cbad6df762f929/videos/real_05_sheep_v4.mp4' },
    '2138674915750588894': { thumb: '2138674867742584833/img/PPyfLb9-fs-YCc2v.jpg' },
    '2138664138725351654': { thumb: '2138607091711676416/img/BKL_41a-56fI8UYB.jpg' },
    '2138635380543127665': { poster: 'https://nus-lins-lab.github.io/AgenDexGraspWeb/assets/video/dynamic.jpg',
      src: 'https://nus-lins-lab.github.io/AgenDexGraspWeb/assets/video/dynamic.mp4' },
    '2138594916179833179': { poster: 'https://hongyuding.site/awesome-lavira/media/d_franka_pnp1.webp',
      src: 'https://hongyuding.site/awesome-lavira/media/d_franka_pnp1.mp4' },
    '2138528279535493449': { thumb: '2138528239484305408/img/NAW4EcYEsn2xVYpe.jpg' },
    '2138338345130578117': { thumb: '2138338019342233600/img/03OdenOOtRny6TcK.jpg' },
    '2138328608167035006': { poster: 'https://anon-openrua.github.io/posters/banana-plate-002.jpg',
      src: 'https://anon-openrua.github.io/videos/banana-plate-002.mp4' },
    '2138217762896187463': { thumb: '2138208700917862400/img/kt3OvPWg4wUMPCGv.jpg' },
    // The submission quotes an earlier post containing the actual recording.
    '2138102343233343809': { thumb: '2125511840130297856/img/brNOQHe8-UNN84kL.jpg', post: '2125513194894750028' },
    '2138098344660754743': { thumb: '2138089206417113088/img/CGcNXyL4Z-_BpKgv.jpg' },
    '2138065188083339317': { thumb: '2138063661017018368/img/owotUAy3SUoVLO2i.jpg' },
    '2138000799385137497': { poster: 'https://hzyjerry.github.io/writing/images/sequence.jpg',
      src: 'https://hzyjerry.github.io/writing/films/sequence.mp4' },
    '2137955092813005272': { poster: 'https://xuyangzz.github.io/images/so101-slot-swap/rounds30.jpg',
      src: 'https://xuyangzz.github.io/images/so101-slot-swap/rounds30.mp4' },
    '2137844493449642312': { thumb: '2137844441213698048/img/RapVcIAYRa1Cgkj8.jpg' },
  };
  const player = document.querySelector('#demo-player');
  const screen = player.querySelector('.demo-screen');
  let widgets;

  function loadX() {
    if (!widgets) {
      widgets = new Promise((resolve, reject) => {
        const script = document.createElement('script');
        script.src = 'https://platform.twitter.com/widgets.js';
        script.onload = () => window.twttr ? window.twttr.ready(resolve) : script.onerror();
        script.onerror = () => { widgets = null; reject(); };
        document.head.append(script);
      });
    }
    return widgets;
  }

  function makeVideo(clip) {
    const video = document.createElement('video');
    video.playsInline = true;
    video.muted = true;
    for (const url of [clip.src, clip.altSrc].filter(Boolean)) {
      const source = document.createElement('source');
      source.src = url;
      video.append(source);
    }
    return video;
  }

  // Only start media after a thumbnail has stayed in view. Two long clips have
  // much smaller preview loops published by their authors.
  const previews = new Map();
  const reducedMotion = matchMedia('(prefers-reduced-motion: reduce)');
  let autoplay;

  function startPreview(button, clip) {
    const media = clip.gif ? new Image() : makeVideo(clip);
    media.setAttribute('aria-hidden', 'true');
    media.className = 'demo-motion';
    media.hidden = true;
    media.onerror = () => media.remove();
    button.append(media);
    if (clip.gif) {
      media.onload = () => { media.hidden = false; };
      media.src = clip.gif;
    } else {
      media.loop = true;
      media.onplaying = () => { media.hidden = false; };
      media.play().catch(() => media.remove());
    }
    return media;
  }

  function syncPreviews() {
    const enabled = autoplay && !document.hidden && !document.querySelector('dialog[open]');
    for (const [button, state] of previews) {
      if (enabled && state.visible) {
        state.timer ??= setTimeout(() => { state.media = startPreview(button, state.clip); }, 200);
      } else if (state.timer) {
        clearTimeout(state.timer);
        state.timer = null;
        const media = state.media;
        if (media instanceof HTMLVideoElement) {
          media.replaceChildren();
          media.load(); // Cancel the previous request, including a partially buffered file.
        }
        media?.remove();
        state.media = null;
      }
    }
  }

  const observer = new IntersectionObserver(entries => {
    for (const entry of entries) previews.get(entry.target).visible = entry.intersectionRatio >= .5;
    syncPreviews();
  }, { threshold: .5 });
  document.addEventListener('visibilitychange', syncPreviews);
  document.addEventListener('toggle', syncPreviews, true);

  function setAutoplay(enabled) {
    autoplay = enabled;
    for (const toggle of document.querySelectorAll('.demo-toggle')) {
      toggle.textContent = toggle.matches(':lang(zh)')
        ? (autoplay ? '暂停预览' : '自动预览')
        : (autoplay ? 'Pause previews' : 'Play previews');
    }
    syncPreviews();
  }

  for (const note of document.querySelectorAll('.demo-note')) {
    const toggle = document.createElement('button');
    toggle.className = 'demo-toggle';
    toggle.onclick = () => setAutoplay(!autoplay);
    note.append(toggle);
  }
  function useMotionPreference() {
    setAutoplay(!reducedMotion.matches && !navigator.connection?.saveData);
  }
  useMotionPreference();
  reducedMotion.addEventListener('change', useMotionPreference);

  function watch(link, clip, post, zh) {
    player.querySelector('strong').textContent = link.textContent;
    player.querySelector('a').href = link.href;
    player.querySelector('button').ariaLabel = zh ? '关闭视频' : 'Close video';
    const slot = document.createElement('div');
    const status = document.createElement('p');
    status.setAttribute('role', 'status');
    screen.replaceChildren(status, slot);
    player.showModal();

    function unavailable() {
      status.textContent = zh ? '视频加载失败，请点右上角的原帖观看。' : 'Video unavailable here. Open the original post above.';
      slot.remove();
    }
    if (clip.src) {
      const video = makeVideo(clip);
      video.controls = true;
      video.ariaLabel = link.textContent;
      video.onerror = video.lastElementChild.onerror = unavailable;
      slot.append(video);
      video.play().catch(() => {}); // Native controls stay available if playback needs another click.
      return;
    }

    status.textContent = zh ? '正在加载 X 视频…' : 'Loading video from X…';
    const timer = setTimeout(unavailable, 12000);
    loadX().then(x => {
      if (slot.isConnected) return x.widgets.createTweet(clip.post || post, slot, {
        dnt: true, conversation: 'none', align: 'center',
        lang: zh ? 'zh-cn' : 'en', theme: document.documentElement.dataset.theme
      });
    }).then(frame => frame ? status.remove() : unavailable(), unavailable)
      .finally(() => clearTimeout(timer));
  }

  player.onclick = event => { if (event.target === player) player.close(); };
  player.onclose = () => {
    screen.querySelector('video')?.pause();
    screen.replaceChildren();
  };

  for (const link of document.querySelectorAll('.robot-demos td:nth-child(2) > a:first-child')) {
    const post = link.pathname.split('/').pop();
    const clip = clips[post];
    if (!clip) continue;
    const zh = link.matches(':lang(zh)');
    const preview = document.createElement(clip.external ? 'a' : 'button');
    preview.className = 'demo-preview';
    if (clip.external) {
      preview.href = link.href;
      preview.target = '_blank';
      preview.rel = 'noopener noreferrer';
      preview.ariaLabel = (zh ? '在 X 观看 ' : 'Watch on X · ') + link.textContent;
    } else {
      preview.ariaLabel = (zh ? '观看 ' : 'Watch ') + link.textContent;
      preview.setAttribute('aria-haspopup', 'dialog');
      preview.onclick = () => watch(link, clip, post, zh);
    }
    const image = new Image();
    image.alt = '';
    image.loading = 'lazy';
    image.referrerPolicy = 'no-referrer';
    image.onerror = () => image.remove();
    image.src = clip.poster || 'https://pbs.twimg.com/amplify_video_thumb/' + clip.thumb;
    preview.append(image);
    link.before(preview);
    if (clip.src) {
      previews.set(preview, { clip });
      observer.observe(preview);
    }
  }
})();
