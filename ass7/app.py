from flask import Flask, request, render_template, redirect, url_for
import requests
from bs4 import BeautifulSoup
from urllib.parse import urljoin, urlparse
import json, re

app = Flask(__name__)

HEADERS = {
    "User-Agent": "Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/120.0 Safari/537.36"
}


def fetch_html(url, timeout=10):
    resp = requests.get(url, headers=HEADERS, timeout=timeout)
    resp.raise_for_status()
    return resp.text


def extract_links(soup, base_url):
    seen = set()
    out = []
    for a in soup.find_all('a', href=True):
        raw = a['href'].strip()
        if not raw or raw.startswith(('mailto:', 'javascript:', 'tel:')):
            continue
        full = urljoin(base_url, raw.split('#')[0])
        parsed = urlparse(full)
        if parsed.scheme not in ('http', 'https'):
            continue
        if full in seen:
            continue
        seen.add(full)
        text = a.get_text(' ', strip=True)[:120]
        out.append({'url': full, 'text': text})
    return out


def parse_json_ld_products(soup, base_url):
    products = []
    for script in soup.find_all('script', type='application/ld+json'):
        try:
            data = json.loads(script.string or '{}')
        except Exception:
            continue
        items = data if isinstance(data, list) else [data]
        for item in items:
            if isinstance(item, dict) and '@graph' in item:
                graph = item['@graph'] if isinstance(item['@graph'], list) else [item['@graph']]
                items.extend(graph)
                continue
            if not isinstance(item, dict):
                continue
            t = item.get('@type', '')
            if isinstance(t, list):
                is_product = 'Product' in t
            else:
                is_product = 'Product' in str(t)
            if is_product or 'offers' in item:
                name = item.get('name')
                image = None
                if item.get('image'):
                    image = item['image'][0] if isinstance(item['image'], list) else item['image']
                price = None
                offers = item.get('offers') or {}
                if isinstance(offers, dict):
                    price = offers.get('price')
                    currency = offers.get('priceCurrency')
                    if price and currency:
                        price = f"{price} {currency}"
                url = item.get('url') or base_url
                products.append({'name': name, 'price': price, 'image': image, 'url': url})
    # dedupe
    uniq = []
    seen = set()
    for p in products:
        k = (p.get('url') or p.get('name') or '')[:300]
        if k in seen: continue
        seen.add(k)
        uniq.append(p)
    return uniq


@app.route('/', methods=['GET', 'POST'])
def index():
    if request.method == 'POST':
        url = request.form.get('url', '').strip()
        if not url:
            return redirect(url_for('index'))
        if not urlparse(url).scheme:
            url = 'http://' + url
        try:
            html = fetch_html(url)
            soup = BeautifulSoup(html, 'lxml')
            links = extract_links(soup, url)
            products = parse_json_ld_products(soup, url)
            # simple pattern-based product link detection
            patt = re.compile(r'(product|/dp/|/prd/|/p/|/item|sku|/gp/product)', re.I)
            for l in links:
                if patt.search(l['url']):
                    products.append({'name': l.get('text') or None, 'price': None, 'image': None, 'url': l['url']})
            # dedupe products
            uniq = []
            seen = set()
            for p in products:
                k = (p.get('url') or p.get('name') or '')[:300]
                if k in seen: continue
                seen.add(k)
                uniq.append(p)
            return render_template('index.html', links=links, products=uniq, url=url)
        except Exception as e:
            return render_template('index.html', error=str(e), url=url)
    return render_template('index.html')


if __name__ == '__main__':
    app.run(debug=True, port=5000)