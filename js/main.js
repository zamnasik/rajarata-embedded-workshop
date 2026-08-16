// Mobile nav toggle
document.addEventListener('DOMContentLoaded', () => {
  const toggle = document.querySelector('.nav-toggle');
  const links = document.querySelector('.nav-links');
  if (toggle && links) {
    toggle.addEventListener('click', () => links.classList.toggle('open'));
  }

  // Theme toggle (light/dark). Current state is already applied by the
  // inline blocking script in <head> — this just wires up the click.
  const themeBtn = document.querySelector('.theme-toggle');
  if (themeBtn) {
    const syncLabels = () => {
      const current = document.documentElement.getAttribute('data-theme') || 'light';
      themeBtn.querySelectorAll('span').forEach(el => {
        el.classList.toggle('active', el.dataset.theme === current);
      });
    };
    syncLabels();
    themeBtn.addEventListener('click', () => {
      const current = document.documentElement.getAttribute('data-theme') || 'light';
      const next = current === 'dark' ? 'light' : 'dark';
      document.documentElement.setAttribute('data-theme', next);
      localStorage.setItem('workshop-theme', next);
      syncLabels();
    });
  }

  // Scroll-reveal
  const revealEls = document.querySelectorAll('.reveal');
  if ('IntersectionObserver' in window && revealEls.length) {
    const io = new IntersectionObserver((entries) => {
      entries.forEach(e => {
        if (e.isIntersecting) {
          e.target.classList.add('in');
          io.unobserve(e.target);
        }
      });
    }, { threshold: 0.15 });
    revealEls.forEach(el => io.observe(el));
  } else {
    revealEls.forEach(el => el.classList.add('in'));
  }
});
