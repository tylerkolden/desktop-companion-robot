// Sections, ticked boxes and downloads.
(() => {
  const secs = [...document.querySelectorAll('main>section')];
  function show() {
    const id = decodeURIComponent(location.hash.slice(1)), t = document.getElementById(id), s = t && t.closest('main>section') || secs[0];
    for (const x of secs) x.classList.toggle('on', x === s);
    for (const a of document.querySelectorAll('nav a')) a.hash === '#' + s.id ? a.setAttribute('aria-current', 'page') : a.removeAttribute('aria-current');
    if (t && t !== s) t.scrollIntoView(); else scrollTo(0, 0);
  }
  addEventListener('hashchange', show); show();
  // Ticks in the guide are remembered in this browser, where it allows that.
  let ticks = {}; try { ticks = JSON.parse(localStorage.getItem('dog-ticks') || '{}'); } catch (e) {}
  document.querySelectorAll('#guide input[type=checkbox]').forEach(b => { const k = b.parentElement.textContent.trim().slice(0, 60); b.checked = !!ticks[k]; b.onchange = () => { ticks[k] = b.checked; try { localStorage.setItem('dog-ticks', JSON.stringify(ticks)); } catch (e) {} }; });
  // From a folder on your computer the links just work. Inside Claude a page has to ask to save a file.
  if (location.protocol !== 'file:' && window.claude && claude.use) claude.use('downloads').then(d => {
    if (!d) return;
    document.querySelectorAll('a[data-file]').forEach(a => a.addEventListener('click', async e => { e.preventDefault(); const was = a.textContent; a.textContent = 'Getting it…'; try { const r = await fetch(a.getAttribute('href')); if (!r.ok) throw 0; await d.save({ filename: a.dataset.file, data: await r.blob() }); a.textContent = was; } catch (x) { a.textContent = 'Not saved. Tap to try again'; } }));
  }).catch(() => {});
})();
