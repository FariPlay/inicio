<!DOCTYPE html>
<html lang="es"><head>
<meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>Panel de negocios — FariPlay</title>
<meta name="robots" content="noindex"><meta name="theme-color" content="#0B1F3A">
<link rel="icon" type="image/png" sizes="48x48" href="favicon-48.png">
<link rel="preconnect" href="https://fonts.googleapis.com"><link href="https://fonts.googleapis.com/css2?family=IBM+Plex+Sans:wght@400;500;600;700&display=swap" rel="stylesheet">
<script src="https://cdn.jsdelivr.net/npm/@supabase/supabase-js@2"></script>
<style>
:root{--navy:#0B1F3A;--ink:#0F1B2D;--ink2:#3B4A5F;--mute:#66758A;--line:#D9E0E9;--bg:#F3F5F8;--bl:#0B4AA6;--bl2:#093A85;--ok:#0E7A4B;--warn:#9A5B00;--bad:#B42318;--f:'IBM Plex Sans',Arial,sans-serif}
*,*::before,*::after{box-sizing:border-box;margin:0;padding:0}
body{font-family:var(--f);background:var(--bg);color:var(--ink);font-size:15px;line-height:1.5;-webkit-font-smoothing:antialiased}
a{color:inherit;text-decoration:none}.w{max-width:1120px;margin:0 auto;padding:0 20px}
:focus-visible{outline:3px solid #7FA9F0;outline-offset:2px}
.top{background:var(--navy);color:#fff;position:sticky;top:0;z-index:20}
.top .w{display:flex;align-items:center;gap:22px;height:60px}
.brand{display:flex;align-items:center;gap:12px}.brand img{height:26px;display:block}.brand b{font-weight:700}
.tag{font-size:.7rem;font-weight:600;letter-spacing:.8px;text-transform:uppercase;border:1px solid rgba(255,255,255,.35);border-radius:4px;padding:3px 8px;color:#C9D6EA}
.tn{display:none;gap:22px;margin-left:12px;font-size:.88rem;font-weight:500;color:#C9D6EA}.tn a:hover{color:#fff}
.who{margin-left:auto;display:flex;align-items:center;gap:12px;font-size:.85rem;color:#C9D6EA}
.who button{background:none;border:1px solid rgba(255,255,255,.35);color:#fff;font:inherit;font-size:.8rem;border-radius:5px;padding:6px 12px;cursor:pointer}
.who button:hover{background:rgba(255,255,255,.1)}
.hd{padding:28px 0 8px;display:flex;flex-wrap:wrap;gap:14px;align-items:flex-end;justify-content:space-between}
.hd h1{font-size:1.5rem;font-weight:700;letter-spacing:-.01em}.hd p{color:var(--mute);font-size:.9rem}
.btns{display:flex;gap:10px;flex-wrap:wrap}
.btn{display:inline-block;font:inherit;font-weight:600;font-size:.88rem;border-radius:6px;padding:10px 18px;cursor:pointer;border:1px solid var(--bl);background:var(--bl);color:#fff}
.btn:hover{background:var(--bl2)}.btn.o{background:#fff;color:var(--bl)}.btn.o:hover{background:#EEF3FA}
.kpis{display:grid;gap:12px;grid-template-columns:1fr 1fr;margin:16px 0 8px}
.kpi{background:#fff;border:1px solid var(--line);border-radius:8px;padding:16px}
.kpi span{display:block;font-size:.74rem;font-weight:600;color:var(--mute);text-transform:uppercase;letter-spacing:.5px}
.kpi b{display:block;font-size:1.55rem;font-weight:700;margin-top:6px;letter-spacing:-.01em;font-variant-numeric:tabular-nums}
.kpi small{color:var(--mute);font-size:.78rem}.kpi.main{border-top:3px solid var(--bl)}.kpi.main b{color:var(--bl)}
section{margin-top:30px}
h2{font-size:1.1rem;font-weight:700;margin-bottom:12px;display:flex;align-items:center;justify-content:space-between;gap:10px}
h2 a{font-size:.82rem;font-weight:600;color:var(--bl)}
.panel{background:#fff;border:1px solid var(--line);border-radius:8px;overflow:hidden}
.tools{display:flex;gap:10px;flex-wrap:wrap;padding:12px;border-bottom:1px solid var(--line);background:#FAFBFC}
.tools input,.tools select{font:inherit;font-size:.88rem;border:1px solid #B9C4D3;border-radius:6px;padding:9px 12px;background:#fff;color:var(--ink)}
.tools input{flex:1;min-width:180px}
table{width:100%;border-collapse:collapse}
th{font-size:.72rem;font-weight:600;color:var(--mute);text-transform:uppercase;letter-spacing:.5px;text-align:left;padding:10px 14px;background:#FAFBFC;border-bottom:1px solid var(--line)}
td{padding:11px 14px;border-bottom:1px solid #EDF0F4;font-size:.9rem;vertical-align:middle}
tr:last-child td{border-bottom:0}tr:hover td{background:#F7F9FC}
.num{text-align:right;font-variant-numeric:tabular-nums;font-weight:600}
.gm{color:var(--mute);font-size:.8rem}
.cta{display:inline-block;font-weight:600;font-size:.8rem;color:var(--bl);border:1px solid var(--bl);border-radius:5px;padding:6px 14px}.cta:hover{background:var(--bl);color:#fff}
.bd{display:inline-block;font-size:.72rem;font-weight:600;border-radius:4px;padding:2px 8px}
.bd.entregado{background:#E3F4EA;color:var(--ok)}.bd.pendiente,.bd.confirmado{background:#FFF4D6;color:var(--warn)}.bd.rechazado{background:#FBE5E5;color:var(--bad)}
.code{font-family:ui-monospace,Menlo,monospace;font-size:.8rem;background:#F3F5F8;border:1px solid var(--line);border-radius:4px;padding:2px 6px}
.cp{background:none;border:0;color:var(--bl);font:inherit;font-size:.78rem;font-weight:600;cursor:pointer;margin-left:6px}
.more{display:block;width:100%;background:#FAFBFC;border:0;border-top:1px solid var(--line);padding:12px;font:inherit;font-weight:600;font-size:.85rem;color:var(--bl);cursor:pointer}
.empty{padding:26px;text-align:center;color:var(--mute);font-size:.9rem}
.sup{margin:30px 0 40px;padding:16px 18px;background:#fff;border:1px solid var(--line);border-left:4px solid var(--bl);border-radius:8px;display:flex;flex-wrap:wrap;gap:10px;justify-content:space-between;align-items:center;font-size:.9rem}
@media(max-width:699px){
 thead{display:none}table,tbody,tr,td{display:block;width:100%}
 tr{padding:12px 14px;border-bottom:1px solid #EDF0F4}td{border:0;padding:2px 0}.num{text-align:left}
 .tr-prod td:first-child{font-weight:600}
 .rowx{display:flex;justify-content:space-between;align-items:center;gap:10px;margin-top:6px}}
@media(min-width:700px){.kpis{grid-template-columns:repeat(4,1fr)}.tn{display:flex}.rowx{display:contents}}
</style></head><body>
<header class="top"><div class="w">
  <a class="brand" href="negocio.html"><img src="logo.png" alt="FariPlay" onerror="this.outerHTML='<b>FariPlay</b>'"><span class="tag">Negocios</span></a>
  <nav class="tn"><a href="#resumen">Resumen</a><a href="#catalogo">Catálogo</a><a href="#pedidos">Pedidos</a><a href="#soporte">Soporte</a></nav>
  <div class="who"><span id="bizName"></span><button type="button" id="bizOut">Cerrar sesión</button></div>
</div></header>
<main class="w">
 <div class="hd" id="resumen"><div><h1>Panel de negocio</h1><p id="bizSub">Cargando tu cuenta…</p></div>
  <div class="btns"><a class="btn" href="recargar.html">Recargar saldo</a><a class="btn o" href="mis-pedidos.html">Historial completo</a></div></div>
 <div class="kpis">
  <div class="kpi main"><span>Saldo disponible</span><b id="kSaldo">—</b><small>Se descuenta al comprar</small></div>
  <div class="kpi"><span>Compras del mes</span><b id="kCompras">—</b><small id="kMes"></small></div>
  <div class="kpi"><span>Gasto del mes</span><b id="kGasto">—</b><small>Pedidos no rechazados</small></div>
  <div class="kpi"><span>Pedidos en proceso</span><b id="kPend">—</b><small>Pendientes de entrega</small></div>
 </div>
 <section id="catalogo"><h2>Catálogo con precios de negocio</h2>
  <div class="panel"><div class="tools"><input id="q" type="search" placeholder="Buscar juego o producto…" aria-label="Buscar"><select id="tp" aria-label="Tipo"><option value="">Todos los tipos</option><option value="topup">Recargas de juegos</option><option value="giftcard">Tarjetas de regalo</option></select></div>
   <table><thead><tr><th>Producto</th><th>Juego o marca</th><th class="num">Tu precio</th><th></th></tr></thead><tbody id="cat"><tr><td colspan="4" class="empty">Cargando catálogo…</td></tr></tbody></table>
   <button type="button" class="more" id="more" style="display:none">Mostrar más productos</button></div></section>
 <section id="pedidos"><h2>Últimos pedidos <a href="mis-pedidos.html">Ver todos →</a></h2>
  <div class="panel"><table><thead><tr><th>Fecha</th><th>Producto</th><th class="num">Total</th><th>Estado</th><th>Código</th></tr></thead><tbody id="ped"><tr><td colspan="5" class="empty">Cargando…</td></tr></tbody></table></div></section>
 <div class="sup" id="soporte"><span><b>Soporte para negocios.</b> ¿Necesitas ayuda con un pedido o con tus precios?</span><a class="btn o" target="_blank" rel="noopener" href="https://wa.me/593992225484?text=Hola%2C%20necesito%20ayuda%20con%20mi%20cuenta%20de%20negocio">Escribir por WhatsApp</a></div>
</main>
<script>
const sb = supabase.createClient("https://zdefkvvodijmrlhxvlrr.supabase.co", "sb_publishable_C0ur5kEiRQ0TYDpgtiaF8Q_w2lCVCQA");
const $ = i => document.getElementById(i), money = n => "$" + Number(n || 0).toFixed(2);
const esc = t => String(t == null ? "" : t).replace(/[&<>"']/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;", '"': "&quot;", "'": "&#39;" }[c]));
async function todo(consulta) { let todos = [], d = 0; for (;;) { const r = await consulta().range(d, d + 999); if (r.error || !r.data) break; todos = todos.concat(r.data); if (r.data.length < 1000) break; d += 1000; } return todos; }
let FILAS = [], MOSTRAR = 40;
function pintarCatalogo() {
  const q = $("q").value.trim().toLowerCase(), tp = $("tp").value;
  const lista = FILAS.filter(f => (!tp || f.tipo === tp) && (!q || (f.nombre + " " + f.juego).toLowerCase().includes(q)));
  const vis = lista.slice(0, MOSTRAR);
  $("cat").innerHTML = vis.length ? vis.map(f => `<tr class="tr-prod"><td>${esc(f.nombre)}</td><td class="gm">${esc(f.juego)}</td><td class="num">${money(f.precio)}</td><td><div class="rowx"><span class="gm" style="display:none"></span><a class="cta" href="checkout.html?id=${encodeURIComponent(f.id)}">Comprar</a></div></td></tr>`).join("") : '<tr><td colspan="4" class="empty">No hay productos con ese filtro.</td></tr>';
  $("more").style.display = lista.length > vis.length ? "block" : "none";
  $("more").textContent = "Mostrar más productos (" + (lista.length - vis.length) + " restantes)";
}
(async () => {
  const { data: { session } } = await sb.auth.getSession();
  if (!session) { location.replace("auth.html"); return; }
  const uid = session.user.id;
  const { data: cuenta } = await sb.from("cuentas_negocio").select("nombre,email,activo").eq("user_id", uid).maybeSingle();
  if (!cuenta || !cuenta.activo) { try { localStorage.removeItem("fpBiz"); } catch (_) {} location.replace("index.html"); return; }
  try { localStorage.setItem("fpBiz", uid); } catch (_) {}
  const nombre = cuenta.nombre || session.user.email;
  $("bizName").textContent = nombre;
  $("bizSub").textContent = "Cuenta de negocio · " + nombre;
  $("bizOut").addEventListener("click", async () => { await sb.auth.signOut(); try { localStorage.removeItem("fpBiz"); } catch (_) {} location.href = "index.html"; });

  const [cat, neg, rec, ped] = await Promise.all([
    todo(() => sb.from("catalogo").select("id,tipo,category_name,offer_name,offer_name_publico,precio_venta").eq("activo", true).order("category_name")),
    todo(() => sb.from("precios_negocio").select("catalogo_id,precio")),
    sb.from("recargas").select("monto").eq("user_id", uid).eq("estado", "confirmado"),
    sb.from("pedidos").select("*").eq("user_id", uid).order("created_at", { ascending: false }).limit(500),
  ]);
  const nmap = {}; neg.forEach(n => nmap[n.catalogo_id] = Number(n.precio));
  FILAS = cat.filter(p => p.precio_venta != null || nmap[p.id] != null).map(p => ({ id: p.id, tipo: p.tipo, juego: p.category_name, nombre: p.offer_name_publico || p.offer_name, precio: nmap[p.id] != null ? nmap[p.id] : Number(p.precio_venta) }))
    .sort((a, b) => a.juego.localeCompare(b.juego) || a.precio - b.precio);
  pintarCatalogo();

  const pedidos = ped.data || [];
  let saldo = 0; (rec.data || []).forEach(r => saldo += Number(r.monto)); pedidos.forEach(p => { if (p.metodo_pago === "Saldo FariPlay") saldo -= Number(p.total); });
  const ini = new Date(); ini.setDate(1); ini.setHours(0, 0, 0, 0);
  const mes = pedidos.filter(p => new Date(p.created_at) >= ini && p.estado !== "rechazado");
  $("kSaldo").textContent = money(saldo);
  $("kCompras").textContent = mes.length;
  $("kMes").textContent = ini.toLocaleDateString("es-EC", { month: "long", year: "numeric" });
  $("kGasto").textContent = money(mes.reduce((s, p) => s + Number(p.total || 0), 0));
  $("kPend").textContent = pedidos.filter(p => p.estado === "pendiente" || p.estado === "confirmado").length;
  const rec8 = pedidos.slice(0, 8);
  $("ped").innerHTML = rec8.length ? rec8.map(p => `<tr><td class="gm">${new Date(p.created_at).toLocaleString("es-EC", { dateStyle: "medium", timeStyle: "short" })}</td><td>${esc(p.offer_name || p.paquete)}</td><td class="num">${money(p.total)}</td><td><span class="bd ${esc(p.estado || "pendiente")}">${esc(p.estado || "pendiente")}</span></td><td>${p.entrega_codigo ? `<span class="code">${esc(p.entrega_codigo)}</span><button class="cp" data-c="${esc(p.entrega_codigo)}">Copiar</button>` : '<span class="gm">—</span>'}</td></tr>`).join("") : '<tr><td colspan="5" class="empty">Todavía no tienes pedidos.</td></tr>';
})();
$("q").addEventListener("input", () => { MOSTRAR = 40; pintarCatalogo(); });
$("tp").addEventListener("change", () => { MOSTRAR = 40; pintarCatalogo(); });
$("more").addEventListener("click", () => { MOSTRAR += 60; pintarCatalogo(); });
document.addEventListener("click", async e => { const b = e.target.closest(".cp"); if (!b) return; try { await navigator.clipboard.writeText(b.dataset.c); b.textContent = "Copiado"; setTimeout(() => b.textContent = "Copiar", 1500); } catch (_) {} });
</script></body></html>
