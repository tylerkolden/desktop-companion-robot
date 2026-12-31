// node print.cjs DRAWINGS_FOLDER PACKAGE_FOLDER : PNG copies of the drawings and PDFs of the guides.
const { chromium } = require('playwright'), fs = require('fs'), path = require('path'), { pathToFileURL } = require('url');
(async () => {
  const [, , draw, pack] = process.argv, b = await chromium.launch();
  for (const f of fs.readdirSync(draw).filter(f => /^dog-\d.*svg$/.test(f))) {
    const s = fs.readFileSync(path.join(draw, f), 'utf8'), [, w, h] = s.match(/viewBox="0 0 (\d+) (\d+)"/), p = await b.newPage({ viewport: { width: +w, height: +h }, deviceScaleFactor: 1.5 });
    await p.setContent('<body style="margin:0">' + s); await p.screenshot({ path: path.join(draw, f.replace('.svg', '.png')) }); await p.close();
    fs.copyFileSync(path.join(draw, f), path.join(pack, 'wiring', f));
  }
  for (const f of ['hands-on-guide', 'reference', 'shopping-list']) {
    const p = await b.newPage(); await p.goto(pathToFileURL(path.resolve(pack, 'guide', f + '.html')).href);
    await p.pdf({ path: path.join(pack, 'guide', f + '.pdf'), format: 'Letter', printBackground: true, margin: { top: '14mm', bottom: '14mm', left: '14mm', right: '14mm' } }); await p.close();
  }
  await b.close();
})();
