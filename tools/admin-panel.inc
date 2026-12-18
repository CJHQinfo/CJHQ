<div class="page" id="page-admin">
<style>
  /* Admin shell (sidebar + main). Admin-only: this file ships in admin.html only. */
  #page-admin .adm-shell{display:grid; grid-template-columns:220px minmax(0,1fr); gap:32px; align-items:start;}
  #page-admin .adm-side{position:sticky; top:84px; border-right:1px solid var(--line); padding-right:18px; max-height:calc(100vh - 100px); overflow:auto;}
  #page-admin #adminTabs{display:flex; flex-direction:column; gap:2px;}
  #page-admin .adm-group{margin:16px 0 4px; padding:0 10px; font-size:.7rem; font-weight:700; letter-spacing:.08em; text-transform:uppercase; color:var(--muted);}
  #page-admin #adminTabs .admin-tab-btn{display:flex; align-items:center; justify-content:space-between; gap:8px; width:100%; margin:0; padding:9px 10px; text-align:left; border:none; border-left:3px solid transparent; border-radius:0 4px 4px 0; font-size:.9rem; font-weight:500; color:var(--charcoal); background:none;}
  #page-admin #adminTabs .admin-tab-btn:hover{background:var(--bg-alt);}
  #page-admin #adminTabs .admin-tab-btn.active{background:var(--c-blue-bg); border-left-color:var(--ink); color:var(--ink); font-weight:700;}
  #page-admin #adminTabs .admin-tab-btn:focus-visible{outline:2px solid var(--c-blue); outline-offset:-2px;}
  #page-admin .adm-tag{font-size:.62rem; font-weight:700; text-transform:uppercase; letter-spacing:.04em; color:var(--c-yellow); background:var(--c-yellow-bg); border-radius:3px; padding:2px 5px;}
  #page-admin .adm-who{margin-top:24px; padding:14px 10px 4px; border-top:1px solid var(--line); font-size:.8rem; color:var(--muted); word-break:break-all;}
  #page-admin .adm-who p{margin:0 0 8px;}
  #page-admin .adm-signout{font-size:.8rem; padding:6px 12px; color:var(--muted); border-color:var(--line);}
  #page-admin .adm-menu-toggle{display:none;}
  #page-admin .adm-main{min-width:0;}
  #page-admin .adm-h2{font-size:1.2rem; margin:0;}
  #page-admin .adm-sub{margin:4px 0 18px; font-size:.85rem; color:var(--muted);}
  #page-admin .adm-muted{color:var(--muted); font-size:.88rem;}
  /* Dashboard: plain sections, no decorative numbers. */
  #page-admin .ana-kpis{display:grid; grid-template-columns:repeat(auto-fit,minmax(150px,1fr)); gap:12px; margin-bottom:18px;}
  #page-admin .ana-kpi{border:1px solid var(--line); border-radius:6px; padding:12px 14px; background:var(--paper);}
  #page-admin .ana-kpi b{display:block; font-size:1.5rem; line-height:1.2;}
  #page-admin .ana-kpi span{font-size:.8rem; color:var(--muted);}
  #page-admin .ana-table{width:100%; border-collapse:collapse; font-size:.86rem;}
  #page-admin .ana-table th{text-align:left; font-weight:600; color:var(--muted); border-bottom:1px solid var(--line); padding:6px 8px;}
  #page-admin .ana-table td{border-top:1px solid var(--bg-alt); padding:6px 8px; vertical-align:top;}
  #page-admin .ana-table td.n{text-align:right; white-space:nowrap;}
  #page-admin .ana-table td.p{word-break:break-all;}
  #page-admin .clr-card .clr-per{display:flex; gap:6px; margin:4px 0 12px;}
  #page-admin .clr-card .clr-per button{flex:1; padding:8px 0; font-size:.85rem; font-weight:600; border:1px solid var(--line); background:var(--paper); border-radius:6px; cursor:pointer;}
  #page-admin .clr-card .clr-per button.on{background:var(--c-blue); color:#fff; border-color:var(--c-blue);}
  #page-admin .clr-card .ana-kpis{grid-template-columns:repeat(auto-fit,minmax(130px,1fr)); gap:8px; margin:0 0 10px;}
  #page-admin .clr-card .ana-kpi{padding:10px 12px;}
  #page-admin .clr-card .ana-kpi b{font-size:1.25rem;}
  @media (max-width:600px){ #page-admin .clr-card .ana-kpis{grid-template-columns:1fr 1fr;} }
  #page-admin .ana-chart{display:flex; align-items:flex-end; gap:2px; height:90px; margin:6px 0 4px;}
  #page-admin .ana-chart div{flex:1; background:var(--c-blue); opacity:.8; min-height:1px; border-radius:2px 2px 0 0;}
  #page-admin .ana-print-head{display:none;}
  #page-admin .ana-trk-row{display:flex; gap:8px; align-items:center; flex-wrap:wrap; padding:6px 0; border-top:1px solid var(--bg-alt); font-size:.86rem;}
  #page-admin .ana-trk-row code{word-break:break-all; background:var(--bg-alt); padding:2px 6px; border-radius:4px;}
  /* Print / Save as PDF from the Analytics tab: only the report prints. The
     class is set just for that print, so no other page's print is affected. */
  @media print{
    body.ana-printing *{visibility:hidden !important;}
    body.ana-printing #tab-analytics, body.ana-printing #tab-analytics *{visibility:visible !important;}
    body.ana-printing #tab-analytics{position:absolute; left:0; top:0; width:100%; display:block !important;}
    body.ana-printing #tab-analytics .ana-actions, body.ana-printing #tab-analytics .ana-links-box,
    body.ana-printing #tab-analytics .adm-sub, body.ana-printing #anaRefresh, body.ana-printing #anaDays,
    body.ana-printing #anaCustom, body.ana-printing label[for="anaDays"]{display:none !important;}
    body.ana-printing #page-admin .ana-print-head{display:block; margin:0 0 12px; font-size:.9rem;}
    body.ana-printing #page-admin .adm-dash section, body.ana-printing #page-admin .ana-kpi{break-inside:avoid;}
    body.ana-printing #page-admin .ana-chart div{-webkit-print-color-adjust:exact; print-color-adjust:exact;}
  }
  #page-admin .adm-dash{display:grid; grid-template-columns:repeat(auto-fit, minmax(280px,1fr)); gap:16px;}
  #page-admin .adm-dash section{border:1px solid var(--line); border-radius:6px; padding:14px 16px; background:var(--paper);}
  #page-admin .adm-dash h3{display:flex; justify-content:space-between; align-items:baseline; gap:8px; font-size:.95rem; margin:0 0 8px;}
  #page-admin .adm-dash h3 button{font-size:.78rem; font-weight:600; color:var(--c-blue); background:none; border:none; cursor:pointer; padding:4px 0;}
  #page-admin .adm-dash ul{list-style:none; margin:0; padding:0;}
  #page-admin .adm-dash li{padding:7px 0; border-top:1px solid var(--bg-alt); font-size:.86rem; display:flex; justify-content:space-between; gap:10px;}
  #page-admin .adm-dash li:first-child{border-top:none;}
  #page-admin .adm-dash li span:last-child{color:var(--muted); white-space:nowrap; font-size:.8rem;}
  #page-admin .adm-flag{color:var(--c-red); font-weight:600;}
  #page-admin .adm-ok{color:var(--c-green);}
  @media (max-width: 860px){
    #page-admin .adm-shell{grid-template-columns:1fr; gap:14px;}
    #page-admin .adm-side{position:static; border-right:none; padding-right:0; max-height:none; overflow:visible; border-bottom:1px solid var(--line); padding-bottom:10px;}
    #page-admin .adm-menu-toggle{display:flex; align-items:center; gap:10px; width:100%; min-height:44px; padding:10px 12px; border:1px solid var(--line); border-radius:6px; background:var(--paper); font-size:.95rem; font-weight:600; color:var(--ink); cursor:pointer;}
    #page-admin #adminTabs{display:none; margin-top:8px;}
    #page-admin .adm-side.open #adminTabs{display:flex;}
    #page-admin #adminTabs .admin-tab-btn{min-height:44px; font-size:.95rem;}
    #page-admin .adm-who{display:none;}
    #page-admin .adm-side.open .adm-who{display:block;}
    #page-admin .admin-input{font-size:16px;}  /* stops iOS zooming into fields */
  }

/* In-page messages and confirm boxes (replace browser pop-ups) */
#admToastHost{position:fixed;right:16px;bottom:16px;z-index:10050;display:flex;flex-direction:column;gap:8px;max-width:min(420px,calc(100vw - 32px));}
.adm-toast{position:relative;background:#fff;border:1px solid var(--line,#ddd);border-left:4px solid #2E7D4F;border-radius:8px;padding:12px 36px 12px 14px;font-size:.88rem;line-height:1.4;box-shadow:0 6px 20px rgba(0,0,0,.12);color:inherit;white-space:pre-line;}
.adm-toast-error{border-left-color:#A23B3B;}
.adm-toast-x{position:absolute;top:6px;right:8px;border:0;background:none;font-size:1.1rem;cursor:pointer;color:var(--muted,#666);}
.adm-modal-back{position:fixed;inset:0;background:rgba(15,23,42,.45);z-index:10040;display:flex;align-items:center;justify-content:center;padding:16px;}
.adm-modal{background:#fff;border-radius:10px;max-width:460px;width:100%;padding:20px;box-shadow:0 12px 40px rgba(0,0,0,.25);max-height:calc(100vh - 32px);overflow:auto;}
.adm-modal-title{font-weight:600;margin:0 0 8px;font-size:1rem;}
.adm-modal-text{margin:0 0 8px;font-size:.88rem;color:var(--muted,#555);}
.adm-modal-row{display:flex;justify-content:flex-end;gap:8px;margin-top:16px;flex-wrap:wrap;}
.adm-modal-field{display:block;margin:10px 0;font-size:.85rem;font-weight:600;}
.adm-modal-field .admin-input{display:block;width:100%;margin-top:4px;font-weight:400;}
.adm-modal-check{display:flex;align-items:center;justify-content:flex-start;gap:8px;font-weight:400;text-align:left;}
.adm-modal-check input{width:auto !important;margin:0;flex:0 0 auto;}
.adm-modal-check span{flex:1 1 auto;}
.btn.adm-danger{background:#A23B3B;border-color:#A23B3B;}

/* EN | FR side by side (layout only) */
.adm-bi{display:grid;grid-template-columns:1fr 1fr;gap:0 16px;}
.adm-bi-col{min-width:0;}
@media (max-width:760px){.adm-bi{grid-template-columns:1fr;}}
  /* Reviewed Home refresh. Other admin tabs, sign-in and public pages keep their layout. */
  body:has(#page-admin.active #adminPanelBox[style*="display: block"] #tab-home:not([style*="display: none"])) > :is(header,footer){display:none;}
  #page-admin:has(#adminPanelBox[style*="display: block"] #tab-home:not([style*="display: none"])){
    --home-ink:#10254c;--home-muted:#495d77;--home-line:#d8e2f0;--home-bg:#f0f4f9;
    background:var(--home-bg);color:var(--home-ink);
  }
  #page-admin:has(#adminPanelBox[style*="display: block"] #tab-home:not([style*="display: none"])) > section{padding:0!important;}
  #page-admin:has(#adminPanelBox[style*="display: block"] #tab-home:not([style*="display: none"])) .adm-wrap{max-width:none!important;padding:0;}
  #page-admin:has(#adminPanelBox[style*="display: block"] #tab-home:not([style*="display: none"])) .adm-entry-title{display:none;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])){margin:0!important;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-shell{grid-template-columns:242px minmax(0,1fr);gap:0;min-height:100vh;}
  #page-admin .adm-home-brand{display:none;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-home-brand{display:grid;justify-items:center;gap:10px;margin:0 0 9px;padding:16px 0 10px;border-bottom:1px solid #e8eef6;color:var(--home-muted);font-size:.66rem;font-weight:750;letter-spacing:.13em;text-transform:uppercase;}
  #page-admin .adm-home-brand img{display:block;width:132px;max-width:100%;height:auto;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-side{top:0;max-height:100vh;min-height:min(100vh,870px);padding:0 15px 12px;border-right:1px solid var(--home-line);background:#fff;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) #adminTabs .admin-tab-btn{position:relative;justify-content:flex-start;padding:6px 12px 6px 35px;border:0;border-radius:7px;color:#263e60;min-height:32px;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) #adminTabs .admin-tab-btn::before{content:"";position:absolute;width:15px;height:15px;left:11px;top:50%;transform:translateY(-50%);background:#5a7398;mask:var(--adm-icon, var(--home-icon)) center/contain no-repeat;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) #adminTabs .admin-tab-btn.active{background:#e5eefb;color:#163c73;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) #adminTabs .admin-tab-btn.active::after{content:"";width:6px;height:6px;border-radius:50%;background:#426fae;margin-left:auto;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-group{margin:9px 0 1px;text-transform:uppercase;font-size:.64rem;letter-spacing:.13em;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-tag{margin-left:auto;color:#345276;background:#edf2fa;border:1px solid #dce6f3;text-transform:none;letter-spacing:0;}
  #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-who{margin-top:16px;padding-top:10px;}
  #page-admin #tab-home .adm-home-top{display:flex;align-items:center;gap:14px;min-height:61px;padding:0 28px;background:#fff;border-bottom:1px solid var(--home-line);font-size:.86rem;}
  #page-admin #tab-home .adm-home-top span{color:var(--home-muted);}
  #page-admin #tab-home .adm-home-body{padding:22px 28px 38px;max-width:1480px;margin:0 auto;}
  #page-admin #tab-home .adm-home-hero{position:relative;isolation:isolate;overflow:hidden;padding:28px 27px 32px;border-radius:14px;background:linear-gradient(110deg,#101f42 35%,#203d6b);color:#fff;}
  #page-admin #tab-home .adm-home-hero::after{content:"";position:absolute;z-index:-1;inset:5% -34% -110% 60%;transform:skewX(-44deg);background:repeating-linear-gradient(90deg,#aecafa38 0 1px,#91b2dd10 1px 23px,transparent 23px 47px);border-left:1px solid #96b5e34f;}
  #page-admin #tab-home .adm-home-hero .adm-home-kicker{color:#c3d3ee;font-size:.68rem;letter-spacing:.16em;font-weight:750;text-transform:uppercase;margin:0 0 4px;}
  #page-admin #tab-home .adm-home-hero h2{font:700 clamp(2rem,3.5vw,2.8rem)/1.1 Georgia,serif;color:#fff;margin:0 0 6px;}
  #page-admin #tab-home .adm-home-hero p{color:#e0ebfc;margin:0;font-size:.97rem;}
  #page-admin #tab-home .adm-home-overview{display:flex;align-items:baseline;justify-content:space-between;gap:8px 16px;flex-wrap:wrap;margin:19px 0 10px;}
  #page-admin #tab-home .adm-home-overview h3{font:700 1.52rem/1.25 Georgia,serif;margin:0;color:var(--home-ink);}
  #page-admin #tab-home #admDashDate{margin:0;font-size:.8rem;color:var(--home-muted);}
  #page-admin #tab-home .adm-dash{grid-template-columns:repeat(2,minmax(0,1fr));gap:14px;}
  #page-admin #tab-home .adm-dash section{min-width:0;padding:16px;border:1px solid var(--home-line);border-radius:12px;background:#fff;box-shadow:0 1px 2px #1b396b07;}
  #page-admin #tab-home .adm-dash section:last-child{grid-column:1/-1;}
  #page-admin #tab-home .adm-home-cardhead{display:flex;align-items:center;gap:11px;flex-wrap:wrap;margin:0 0 10px;}
  #page-admin #tab-home .adm-home-cardicon{width:36px;height:36px;flex:none;display:grid;place-items:center;border-radius:9px;background:#e9f0fb;color:#2d5e9f;}
  #page-admin #tab-home [data-home-card="linkaudit"] .adm-home-cardicon{background:#fdf1db;color:#8b5209;}
  #page-admin #tab-home [data-home-card="visibility"] .adm-home-cardicon{background:#eaf0f5;color:#475f79;}
  #page-admin #tab-home .adm-home-cardicon svg{height:18px;width:18px;}
  #page-admin #tab-home .adm-home-cardcopy{min-width:0;flex:1 1 145px;}
  #page-admin #tab-home .adm-home-cardcopy h4{font-size:1rem;line-height:1.25;margin:0;color:var(--home-ink);}
  #page-admin #tab-home .adm-home-cardcopy p{font-size:.76rem;margin:2px 0 0;color:var(--home-muted);}
  #page-admin #tab-home [data-adm-go]{margin-left:auto;min-height:36px;padding:3px 0 3px 8px;font-size:.76rem;font-weight:700;color:#23508b;border:0;background:none;cursor:pointer;}
  #page-admin #tab-home [data-adm-go]:hover{text-decoration:underline;}
  #page-admin #tab-home [data-adm-go]:focus-visible{outline:2px solid #275891;outline-offset:3px;}
  #page-admin #tab-home .adm-dash li{padding:8px 0;border-top:1px solid #e7edf5;align-items:baseline;font-size:.86rem;}
  #page-admin #tab-home .adm-dash li>span{min-width:0;overflow-wrap:anywhere;}
  #page-admin #tab-home .adm-dash li>span:last-child{white-space:normal;text-align:right;color:var(--home-muted);}
  #page-admin #tab-home .adm-home-badge{display:inline-block;border-radius:6px;padding:2px 7px;color:#214d83;background:#e7effb;font-weight:700;font-size:.73rem;}
  #page-admin #tab-home .adm-home-badge.is-live{color:#205a3c;background:#e3f3eb;}
  #page-admin #tab-home .adm-home-badge.is-soon{color:#78480d;background:#fdf0d9;}
  @media(max-width:1080px){#page-admin #tab-home .adm-home-cardcopy{flex-basis:115px;}}
  @media(max-width:860px){
    #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-shell{grid-template-columns:1fr;}
    #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-side{min-height:0;max-height:none;padding:10px 14px;border-right:0;}
    #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) .adm-home-brand{display:none;}
    #page-admin #adminPanelBox:has(#tab-home:not([style*="display: none"])) #adminTabs .admin-tab-btn{min-height:44px;}
    #page-admin #tab-home .adm-home-top{min-height:43px;padding:0 15px;}
    #page-admin #tab-home .adm-home-body{padding:14px 14px 30px;}
  }
  @media(max-width:640px){#page-admin #tab-home .adm-dash{grid-template-columns:1fr;}#page-admin #tab-home .adm-home-hero{padding:22px 16px;}#page-admin #tab-home [data-adm-go]{min-height:44px;}}
  #page-admin #adminTabs [data-tab="home"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Crect%20x%3D%223%22%20y%3D%223%22%20width%3D%227%22%20height%3D%227%22%20rx%3D%221%22%2F%3E%3Crect%20x%3D%2214%22%20y%3D%223%22%20width%3D%227%22%20height%3D%227%22%20rx%3D%221%22%2F%3E%3Crect%20x%3D%223%22%20y%3D%2214%22%20width%3D%227%22%20height%3D%227%22%20rx%3D%221%22%2F%3E%3Crect%20x%3D%2214%22%20y%3D%2214%22%20width%3D%227%22%20height%3D%227%22%20rx%3D%221%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="pages"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M6%203h8l4%204v14H6zM14%203v5h5M9%2012h6m-6%204h6%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="content"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M4%205h16M4%2010h13M4%2015h10M4%2020h7%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="notices"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M18%208a6%206%200%200%200-12%200c0%206-3%206-3%208h18c0-2-3-2-3-8m-8%2011a2%202%200%200%200%204%200%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="resources"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22m10%2013%204-4m-6%207-2%202a3%203%200%200%201-4-4l4-4a3%203%200%200%201%204%200m4-2%202-2a3%203%200%200%201%204%204l-4%204a3%203%200%200%201-4%200%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="forwardlinks"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M20%2013v7H4V4h7m4%200h5v5m0-5-9%209%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="partners"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Ccircle%20cx%3D%229%22%20cy%3D%228%22%20r%3D%223%22%2F%3E%3Cpath%20d%3D%22M2%2020v-2a4%204%200%200%201%204-4h6a4%204%200%200%201%204%204v2m1-15a3%203%200%200%201%200%206m5%209v-2a4%204%200%200%200-3-4%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="calendar"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Crect%20x%3D%223%22%20y%3D%225%22%20width%3D%2218%22%20height%3D%2216%22%20rx%3D%222%22%2F%3E%3Cpath%20d%3D%22M7%203v4m10-4v4M3%2010h18%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="askcjhq"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M4%2020v-6a8%208%200%201%201%204%205zm6-10a2%202%200%201%201%203%202c-1%201-1%201-1%202m0%203h.01%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="messages"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Crect%20x%3D%223%22%20y%3D%225%22%20width%3D%2218%22%20height%3D%2214%22%20rx%3D%222%22%2F%3E%3Cpath%20d%3D%22m4%207%208%206%208-6%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="linkaudit"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Ccircle%20cx%3D%2212%22%20cy%3D%2212%22%20r%3D%229%22%2F%3E%3Cpath%20d%3D%22M12%207v6m0%204h.01%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="analytics"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M4%203v17h17M8%2016v-4m5%204V7m5%209v-6%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="settings"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M3%206h6m4%200h8M3%2012h12m4%200h2M3%2018h2m4%200h12%22%2F%3E%3Ccircle%20cx%3D%2211%22%20cy%3D%226%22%20r%3D%222%22%2F%3E%3Ccircle%20cx%3D%2217%22%20cy%3D%2212%22%20r%3D%222%22%2F%3E%3Ccircle%20cx%3D%227%22%20cy%3D%2218%22%20r%3D%222%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="visibility"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22M2%2012s4-6%2010-6%2010%206%2010%206-4%206-10%206-10-6-10-6Z%22%2F%3E%3Ccircle%20cx%3D%2212%22%20cy%3D%2212%22%20r%3D%222%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="staff"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Cpath%20d%3D%22m12%2022%201-1c4-3%207-5%207-11V6l-8-4-8%204v4c0%206%203%208%207%2011zM9%2012l2%202%204-4%22%2F%3E%3C%2Fsvg%3E");}
  #page-admin #adminTabs [data-tab="history"]{--adm-icon:url("data:image/svg+xml,%3Csvg%20xmlns%3D%22http%3A%2F%2Fwww.w3.org%2F2000%2Fsvg%22%20viewBox%3D%220%200%2024%2024%22%20fill%3D%22none%22%20stroke%3D%22currentColor%22%20stroke-width%3D%221.7%22%20stroke-linecap%3D%22round%22%20stroke-linejoin%3D%22round%22%3E%3Ccircle%20cx%3D%2212%22%20cy%3D%2212%22%20r%3D%229%22%2F%3E%3Cpath%20d%3D%22M12%207v5l3%202%22%2F%3E%3C%2Fsvg%3E");}
</style>
  <section style="padding-top:56px; min-height:70vh;">
    <div class="section-inner adm-wrap" style="max-width:1180px;">
      <span class="eyebrow adm-entry-title">CJHQ Staff</span>
      <h1 class="adm-entry-title" style="font-size:1.8rem; margin-top:10px;">Site Admin</h1>

      <div id="adminLoginBox" class="card" style="max-width:360px; margin-top:20px;">
        <p style="font-size:.9rem; color:var(--muted);">Sign in with your CJHQ staff account to manage the site.</p>
        <label for="adminEmailInput" style="display:block; font-size:.82rem; font-weight:600; margin-bottom:4px;">Email</label>
        <input type="email" id="adminEmailInput" autocomplete="username" style="width:100%; padding:10px 12px; border:1px solid var(--line); border-radius:6px; font-size:1rem; margin-bottom:10px;">
        <label for="adminPasswordInput" style="display:block; font-size:.82rem; font-weight:600; margin-bottom:4px;">Password</label>
        <input type="password" id="adminPasswordInput" autocomplete="current-password" style="width:100%; padding:10px 12px; border:1px solid var(--line); border-radius:6px; font-size:1rem; margin-bottom:10px;">
        <button class="btn dark" id="adminLoginBtn" style="width:100%;">Sign In</button>

        <div style="display:flex; align-items:center; gap:10px; margin:14px 0 12px;">
          <span style="flex:1; height:1px; background:var(--line);"></span>
          <span style="font-size:.78rem; color:var(--muted);">or</span>
          <span style="flex:1; height:1px; background:var(--line);"></span>
        </div>

        <button class="btn outline" id="adminGoogleBtn" style="width:100%; display:flex; align-items:center; justify-content:center; gap:10px; color:var(--ink); border-color:var(--line);">
          <svg width="17" height="17" viewBox="0 0 48 48" aria-hidden="true" style="flex-shrink:0;">
            <path fill="#4285F4" d="M45.1 24.5c0-1.6-.1-3.1-.4-4.5H24v8.5h11.8c-.5 2.7-2 5-4.3 6.6v5.5h7C42.6 36.7 45.1 31.1 45.1 24.5z"/>
            <path fill="#34A853" d="M24 46c5.8 0 10.7-1.9 14.3-5.2l-7-5.5c-1.9 1.3-4.4 2.1-7.3 2.1-5.6 0-10.4-3.8-12.1-8.9H4.7v5.6C8.3 41.3 15.6 46 24 46z"/>
            <path fill="#FBBC05" d="M11.9 28.5c-.4-1.3-.7-2.7-.7-4.5s.3-3.2.7-4.5v-5.6H4.7C3.1 17.1 2.2 20.4 2.2 24s.9 6.9 2.5 10.1l7.2-5.6z"/>
            <path fill="#EA4335" d="M24 9.5c3.2 0 6 1.1 8.2 3.2l6.2-6.2C34.7 3 29.8 1 24 1 15.6 1 8.3 5.7 4.7 13.9l7.2 5.6C13.6 14.4 18.4 9.5 24 9.5z"/>
          </svg>
          <span>Sign in with Google</span>
        </button>

        <p id="adminLoginError" style="color:#A23B3B; font-size:.85rem; margin-top:8px; display:none;"></p>
      </div>

      <div id="adminPanelBox" style="display:none; margin-top:20px;">
        <div class="adm-shell">
        <aside class="adm-side">
          <div class="adm-home-brand"><img src="/cjhq-logo.png" alt="CJHQ" width="132"><span>CJHQ Website Admin</span></div>
          <button type="button" class="adm-menu-toggle" id="admMenuToggle" aria-expanded="false" aria-controls="adminTabs">
            <span class="adm-menu-icon" aria-hidden="true">&#9776;</span>
            <span id="admMenuCurrent">Home</span>
          </button>
          <nav id="adminTabs" aria-label="Admin sections">
            <button class="admin-tab-btn active" data-tab="home">Home</button>
            <p class="adm-group">Content</p>
            <button class="admin-tab-btn" data-tab="pages">Pages</button>
            <button class="admin-tab-btn" data-tab="content">Page Content</button>
            <button class="admin-tab-btn" data-tab="notices">Notices &amp; Popups</button>
            <button class="admin-tab-btn" data-tab="resources">Resource Links</button>
            <button class="admin-tab-btn" data-tab="forwardlinks">Forward Links</button>
            <button class="admin-tab-btn" data-tab="partners">Partners</button>
            <p class="adm-group">Community</p>
            <button class="admin-tab-btn" data-tab="calendar">Calendar</button>
            <button class="admin-tab-btn" data-tab="askcjhq">Ask CJHQ <span class="adm-tag">Test mode</span></button>
            <p class="adm-group">Inbox</p>
            <button class="admin-tab-btn" data-tab="messages">Messages</button>
            <button class="admin-tab-btn" data-tab="linkaudit">Link Audit &amp; Reports</button>
            <button class="admin-tab-btn" data-tab="analytics">Analytics</button>
            <p class="adm-group">Settings</p>
            <button class="admin-tab-btn" data-tab="settings">Site Settings</button>
            <button class="admin-tab-btn" data-tab="visibility">Publishing</button>
            <button class="admin-tab-btn" data-tab="staff">Staff Access</button>
            <button class="admin-tab-btn" data-tab="history">Change History</button>
          </nav>
          <div class="adm-who">
            <p>Signed in as <span id="adminSignedInAs"></span></p>
            <button class="btn admin-btn-outline adm-signout" id="adminLogoutBtn">Sign out</button>
          </div>
        </aside>
        <div class="adm-main">
        <div id="adminFirebaseWarning" class="notice" style="display:none; margin-bottom:20px; background:#FBF3DD; border-color:#B4881A;">
          <strong>Not signed in.</strong> Saving is unavailable until you sign in with a CJHQ staff account. Anything you change here will not be saved.
        </div>


        <!-- ===== TAB: HOME (dashboard) =====
             Read-only summary built from the same collections the tabs use.
             Nothing here writes to Firestore. -->
        <div class="admin-tab-panel" id="tab-home">
          <div class="adm-home-top"><strong>Site Admin</strong><span aria-hidden="true">/</span><span>Home</span></div>
          <div class="adm-home-body">
            <div class="adm-home-hero"><p class="adm-home-kicker">CJHQ Staff Workspace</p><h2>Home</h2><p>See new messages, upcoming updates and issues to review.</p></div>
            <div class="adm-home-overview"><h3>Website overview</h3><p id="admDashDate"></p></div>
            <div id="admDashboard" class="adm-dash"><p class="adm-muted">Loading&hellip;</p></div>
          </div>
        </div>


        <!-- ===== TAB: PAGES ===== -->
        <div class="admin-tab-panel" id="tab-pages" style="display:none;">
          <h2 style="font-size:1.2rem;">Site Pages</h2>
          <p style="font-size:.88rem; color:var(--muted);">Every built-in page on the site. Click "View" to open it, or "Deactivate" to hide it from navigation and visitors (without deleting anything — you can reactivate any time).</p>
          <div id="pagesList"></div>

          <h3 style="font-size:.95rem; margin-top:28px;">Add a New Page</h3>
          <p style="font-size:.82rem; color:var(--muted);">Creates a brand-new page with its own web address. Optionally add it to the main navigation menu.</p>
          <form id="customPageForm" class="card" style="margin:16px 0;">
            <input type="hidden" id="customPageId">
            <label class="admin-label">Page Address (letters, numbers, and dashes only — this becomes yoursite.com#your-slug)</label>
            <input type="text" id="customPageSlug" class="admin-input" placeholder="e.g. community-events">
            <label class="admin-label">Title — English</label>
            <input type="text" id="customPageTitleEn" class="admin-input">
            <label class="admin-label">Title — French</label>
            <input type="text" id="customPageTitleFr" class="admin-input">
            <label class="admin-label">Content format</label>
            <div style="display:flex; gap:16px; align-items:center; flex-wrap:wrap; margin-bottom:6px;">
              <label style="display:flex; align-items:center; gap:6px; font-size:.88rem;">
                <input type="radio" name="customPageBodyFormat" id="customPageFormatHtml" value="html" checked> HTML
              </label>
              <label style="display:flex; align-items:center; gap:6px; font-size:.88rem;">
                <input type="radio" name="customPageBodyFormat" id="customPageFormatText" value="text"> Plain text
              </label>
              <span id="customPageFormatHint" style="font-size:.8rem; color:var(--muted);"></span>
            </div>

            <label class="admin-label">Content — English</label>
            <textarea id="customPageBodyEn" rows="8" class="admin-input"></textarea>
            <div style="margin:6px 0 12px;">
              <input type="file" id="customPageFileEn" accept=".html,.htm,.txt,text/html,text/plain" style="display:none;">
              <button type="button" class="admin-small-btn" id="customPageFileEnBtn">Load from a file…</button>
              <span id="customPageFileEnName" style="font-size:.8rem; color:var(--muted); margin-left:8px;"></span>
            </div>

            <label class="admin-label">Content — French</label>
            <textarea id="customPageBodyFr" rows="8" class="admin-input"></textarea>
            <div style="margin:6px 0 4px;">
              <input type="file" id="customPageFileFr" accept=".html,.htm,.txt,text/html,text/plain" style="display:none;">
              <button type="button" class="admin-small-btn" id="customPageFileFrBtn">Load from a file…</button>
              <span id="customPageFileFrName" style="font-size:.8rem; color:var(--muted); margin-left:8px;"></span>
            </div>
            <label style="display:flex; align-items:center; gap:8px; margin-top:10px; font-size:.88rem;">
              <input type="checkbox" id="customPageShowNav"> Show in main navigation menu
            </label>
            <div id="customPageNavLabelFields" style="display:none; margin-top:8px;">
              <label class="admin-label">Nav Menu Label — English</label>
              <input type="text" id="customPageNavEn" class="admin-input">
              <label class="admin-label">Nav Menu Label — French</label>
              <input type="text" id="customPageNavFr" class="admin-input">
            </div>

            <hr style="margin:18px 0; border:none; border-top:1px solid var(--line);">
            <h3 style="font-size:.95rem; margin:0 0 4px;">When the page is public</h3>
            <p style="font-size:.84rem; color:var(--muted); margin:0 0 12px;">
              These dates control the whole public life of the page, not just the homepage.
              Outside them the page is not reachable at all — not by its address, not from the
              menu, not from the homepage. It stays here for you to edit either way.
              <strong>For a temporary page, set both dates.</strong> Leave a date blank only if
              you really mean "no limit" on that end.
            </p>
            <label style="display:flex; align-items:center; gap:8px; font-size:.88rem;">
              <input type="checkbox" id="customPagePublished" checked> Published
            </label>
            <div style="display:flex; gap:12px; flex-wrap:wrap; margin-top:10px;">
              <div style="flex:1 1 200px;">
                <label class="admin-label">Start Date (first day it is public)</label>
                <input type="date" id="customPageStart" class="admin-input">
              </div>
              <div style="flex:1 1 200px;">
                <label class="admin-label">End Date (last day it is public)</label>
                <input type="date" id="customPageEnd" class="admin-input">
              </div>
            </div>
            <p id="customPageStatusPreview" style="font-size:.84rem; margin:10px 0 0;"></p>

            <!-- ===== Sharing =====
                 Every live temporary page gets a real preview file at its own
                 address /<slug> (plus /notice/<slug> for links shared earlier),
                 generated from Firestore every 15 minutes by the Notice Pages
                 workflow, so a posted link previews with the page's own title
                 and card. The share link IS the page address: derived from the
                 address field above, it follows a rename with no second place
                 to update. -->
            <h3 style="font-size:.95rem; margin:18px 0 4px;">Sharing</h3>
            <div id="customPageShareBox" data-ready="0" class="card"
                 style="margin:8px 0 0; background:var(--bg-alt); border-color:var(--line);">
              <p style="margin:0 0 2px; font-size:.78rem; font-weight:600; letter-spacing:.06em; text-transform:uppercase; color:var(--muted);">Share link</p>
              <p id="customPageShareUrl" style="margin:0 0 8px; font-size:.9rem; word-break:break-all;">Enter a page address above to get the share link.</p>
              <div style="display:flex; gap:8px; flex-wrap:wrap; align-items:center;">
                <button type="button" class="admin-small-btn" id="customPageShareCopy" disabled>Copy Share Link</button>
                <button type="button" class="admin-small-btn" id="customPageShareOpen" disabled>Open Share Link</button>
                <button type="button" class="admin-small-btn" id="customPageShareWhatsApp" disabled>WhatsApp</button>
                <button type="button" class="admin-small-btn" id="customPageShareEmail" disabled>Email</button>
                <span id="customPageShareMsg" style="font-size:.82rem; opacity:0; transition:opacity .2s;"></span>
              </div>

              <p style="margin:14px 0 0; font-size:.82rem; color:var(--muted); line-height:1.5;">
                Post the <strong>share link</strong> on WhatsApp, Facebook or elsewhere &mdash; it is
                the page's own address. The preview shows this page's own title and a card with its
                name, generated automatically within about 15&ndash;30 minutes of publishing. The
                visitor is taken to this specific page. If the page is not published, or is outside
                its dates, the visitor sees the normal &ldquo;page not found&rdquo; instead. Old links
                in the /notice/&hellip; forms keep working.
              </p>
            </div>

            <h3 style="font-size:.95rem; margin:18px 0 4px;">Homepage</h3>
            <label style="display:flex; align-items:center; gap:8px; font-size:.88rem;">
              <input type="checkbox" id="customPageShowHome"> Display on homepage while the page is live
            </label>
            <div id="customPageHomeFields" style="display:none; margin-top:10px;">
              <label class="admin-label">How it appears</label>
              <select id="customPageHomeStyle" class="admin-input">
                <option value="tile">Tile — title, short text and a button</option>
                <option value="button">Button — a single button, nothing else</option>
              </select>
              <label class="admin-label">Button Label — English (optional, defaults to the title)</label>
              <input type="text" id="customPageHomeCtaEn" class="admin-input">
              <label class="admin-label">Button Label — French</label>
              <input type="text" id="customPageHomeCtaFr" class="admin-input">
              <label class="admin-label">Tile Text — English (optional, tile only)</label>
              <input type="text" id="customPageHomeBlurbEn" class="admin-input">
              <label class="admin-label">Tile Text — French</label>
              <input type="text" id="customPageHomeBlurbFr" class="admin-input">
            </div>
            <hr style="margin:18px 0; border:none; border-top:1px solid var(--line);">
            <div style="display:flex; align-items:center; justify-content:space-between; gap:12px; flex-wrap:wrap;">
              <h3 style="font-size:.95rem; margin:0;">Preview</h3>
              <div style="display:flex; gap:6px;">
                <button type="button" class="admin-small-btn" id="customPagePreviewEnBtn" aria-pressed="true">English</button>
                <button type="button" class="admin-small-btn" id="customPagePreviewFrBtn" aria-pressed="false">Français</button>
              </div>
            </div>
            <p style="font-size:.82rem; color:var(--muted); margin:6px 0 10px;">
              Exactly how the page will look to a visitor — the same rendering, the same cleaning of unsafe
              markup. It updates as you type. Nothing here is saved until you press Save Page.
            </p>
            <div id="customPagePreview" class="ctc-page-preview">
              <h1 id="customPagePreviewTitle"></h1>
              <div id="customPagePreviewBody"></div>
            </div>

            <div style="margin-top:14px; display:flex; gap:10px;">
              <button type="submit" class="btn dark" id="customPageSaveBtn">Save Page</button>
              <button type="button" class="btn admin-btn-outline" id="customPageCancelBtn">Cancel Edit</button>
            </div>
          </form>

          <h3 style="font-size:.95rem;">Pages Added Here</h3>
          <div id="customPageBackfillBar" style="display:none; margin:0 0 12px; padding:12px 14px;
               border:1px solid #E0C97F; background:#FDF8E7; border-radius:8px; font-size:.86rem;">
            <strong>One-time update needed.</strong>
            <span id="customPageBackfillMsg"></span>
            <button type="button" class="admin-small-btn" id="customPageBackfillBtn" style="margin-left:8px;">Update now</button>
          </div>
          <div id="customPagesList"></div>
        </div>

        <!-- ===== TAB: PAGE CONTENT ===== -->
        <div class="admin-tab-panel" id="tab-content" style="display:none;">
          <h2 style="font-size:1.2rem;">Page Content</h2>
          <p style="font-size:.88rem; color:var(--muted);">
            Edit any heading or paragraph on the site's main pages. Changes save per block, in both languages,
            and apply immediately for all visitors. If you leave a field blank, the site falls back to its
            original wording for that block.
          </p>
          <label class="admin-label" style="margin-top:14px;">Choose a page</label>
          <select id="contentPageSelect" class="admin-input"></select>
          <div id="contentBlocksList" style="margin-top:16px;"></div>
        </div>

        <!-- ===== TAB: CHANGE HISTORY ===== -->
        <div class="admin-tab-panel" id="tab-history" style="display:none;">
          <h2 style="font-size:1.2rem;">Change History</h2>
          <p style="font-size:.88rem; color:var(--muted);">Every save and delete made in this admin, newest first, with who made it. "Restore earlier version" puts back what was there before that change; the restore is recorded too, so nothing is lost.</p>
          <p id="historyOffNote" class="card" style="font-size:.88rem;">Change history is not switched on yet. It starts recording once its database rule is published.</p>
          <label class="admin-label" style="margin-top:10px;">Show</label>
          <select id="historyFilter" class="admin-input" onchange="renderAdminHistory()">
            <option value="">All sections</option>
            <option value="custom_pages">Pages</option>
            <option value="content_overrides">Page Content</option>
            <option value="notices">Notices &amp; Popups</option>
            <option value="resources">Resource Links</option>
            <option value="partners">Partners</option>
            <option value="events">Calendar</option>
            <option value="settings">Site Settings</option>
            <option value="page_settings">Publishing</option>
            <option value="staff">Staff Access</option>
          </select>
          <div id="historyList" style="margin-top:14px;"></div>
        </div>

        <!-- ===== TAB: NOTICES & POPUPS ===== -->
        <div class="admin-tab-panel" id="tab-notices" style="display:none;">
          <h2 style="font-size:1.2rem;">Site Notices &amp; Popups</h2>
          <p style="font-size:.88rem; color:var(--muted);">Notices appear as a dismissible bar at the top of every page. Popups appear once per visitor session as a modal.</p>

          <form id="noticeForm" class="card" style="margin:16px 0;">
            <input type="hidden" id="noticeId">
            <input type="hidden" id="noticeSource" value="notices">
            <label class="admin-label">Type</label>
            <select id="noticeType" class="admin-input">
              <option value="banner">Banner (top of every page)</option>
              <option value="popup">Popup (once per visit)</option>
            </select>
            <label class="admin-label">Style</label>
            <select id="noticeStyle" class="admin-input">
              <option value="info">Info (neutral)</option>
              <option value="warning">Warning (yellow)</option>
              <option value="urgent">Urgent (red)</option>
            </select>
            <label class="admin-label">Title — English</label>
            <input type="text" id="noticeTitleEn" class="admin-input">
            <label class="admin-label">Title — French</label>
            <input type="text" id="noticeTitleFr" class="admin-input">
            <label class="admin-label">Message — English</label>
            <textarea id="noticeBodyEn" rows="2" class="admin-input"></textarea>
            <label class="admin-label">Message — French</label>
            <textarea id="noticeBodyFr" rows="2" class="admin-input"></textarea>
            <!-- Scheduling lives here, with the notice itself, rather than in the
                 Publishing tab: the dates are part of the notice you are writing. -->
            <div class="vis-dates" style="margin-top:14px;">
              <div>
                <label for="noticeStartsOn">Start date</label>
                <input type="date" id="noticeStartsOn" class="admin-input">
              </div>
              <div>
                <label for="noticeEndsOn">End date</label>
                <input type="date" id="noticeEndsOn" class="admin-input">
              </div>
              <p>Leave blank for no limit. Dates are inclusive: an end date of 5 September stays visible all day on the 5th.</p>
            </div>
            <label style="display:flex; align-items:center; gap:8px; margin-top:12px; font-size:.88rem;">
              <input type="checkbox" id="noticeActive" checked> Active (visible on site)
            </label>
            <label style="display:flex; align-items:center; gap:8px; margin-top:8px; font-size:.88rem;">
              <input type="checkbox" id="noticeDraft"> Save as draft (keep working on it — never shows publicly)
            </label>
            <div style="margin-top:14px; display:flex; gap:10px;">
              <button type="submit" class="btn dark" id="noticeSaveBtn">Save Notice</button>
              <button type="button" class="btn admin-btn-outline" id="noticeCancelBtn">Cancel Edit</button>
            </div>
            <div style="margin-top:10px; display:flex; gap:10px; flex-wrap:wrap; align-items:center;">
              <span style="font-size:.82rem; color:var(--muted);">Preview (nothing is saved):</span>
              <button type="button" class="admin-small-btn" onclick="admPreviewNotice('en')">Preview EN</button>
              <button type="button" class="admin-small-btn" onclick="admPreviewNotice('fr')">Preview FR</button>
            </div>
          </form>

          <div id="noticesList"></div>
        </div>

        <!-- ===== TAB: SITE SETTINGS ===== -->
        <div class="admin-tab-panel" id="tab-settings" style="display:none;">
          <h2 style="font-size:1.2rem;">Site Settings</h2>
          <p style="font-size:.88rem; color:var(--muted);">These values are used across the site — header, footer, and contact page. Changes apply everywhere once saved.</p>

          <form id="settingsForm" class="card" style="margin:16px 0;">
            <h3 style="font-size:.95rem;">Organization Name</h3>
            <label class="admin-label">English</label>
            <input type="text" id="setOrgEn" class="admin-input" placeholder="The Jewish Hasidic Council of Quebec">
            <label class="admin-label">French</label>
            <input type="text" id="setOrgFr" class="admin-input" placeholder="Le Conseil des Juifs Hassidiques du Québec">

            <h3 style="font-size:.95rem; margin-top:18px;">Contact Information</h3>
            <label class="admin-label">Street Address — English</label>
            <input type="text" id="setAddrEn" class="admin-input" placeholder="1040 Van Horne Ave, Outremont, QC, H2V 1J5, CANADA">
            <label class="admin-label">Street Address — French</label>
            <input type="text" id="setAddrFr" class="admin-input" placeholder="1040, avenue Van Horne, Outremont (Québec) H2V 1J5, CANADA">
            <label class="admin-label">Phone</label>
            <input type="text" id="setPhone" class="admin-input" placeholder="(514) 844-2121">
            <label class="admin-label">Email</label>
            <input type="text" id="setEmail" class="admin-input" placeholder="info@cjhq.org">

            <h3 style="font-size:.95rem; margin-top:18px;">Social Media</h3>
            <label class="admin-label">Facebook URL</label>
            <input type="text" id="setFacebook" class="admin-input" placeholder="https://www.facebook.com/CJHQinfo">
            <label class="admin-label">X (Twitter) URL</label>
            <input type="text" id="setX" class="admin-input" placeholder="https://x.com/CJHQinfo">

            <h3 style="font-size:.95rem; margin-top:18px;">Footer Tagline</h3>
            <label class="admin-label">English</label>
            <input type="text" id="setTaglineEn" class="admin-input">
            <label class="admin-label">French</label>
            <input type="text" id="setTaglineFr" class="admin-input">

            <h3 style="font-size:.95rem; margin-top:18px;">Logo</h3>
            <p style="font-size:.78rem; color:var(--muted); margin:0 0 8px;">Leave blank to keep the logo currently built into the site. If set, this image replaces it in the header everywhere.</p>
            <label class="admin-label">Logo Image URL</label>
            <input type="text" id="setLogoUrl" class="admin-input" placeholder="https://example.com/logo.png">
            <div class="img-upload" data-img-upload="setLogoUrl"></div>

            <h3 style="font-size:.95rem; margin-top:18px;">Brand Colors</h3>
            <p style="font-size:.78rem; color:var(--muted); margin:0 0 8px;">Changes the site's two main brand colors everywhere they're used — headings, buttons, links, and accents.</p>
            <div style="display:flex; gap:16px; flex-wrap:wrap;">
              <div>
                <label class="admin-label">Primary (dark)</label>
                <input type="color" id="setColorPrimary" value="#0E2149" style="width:60px; height:38px; border:1px solid var(--line); border-radius:6px; cursor:pointer;">
              </div>
              <div>
                <label class="admin-label">Accent</label>
                <input type="color" id="setColorAccent" value="#2F4C7A" style="width:60px; height:38px; border:1px solid var(--line); border-radius:6px; cursor:pointer;">
              </div>
              <div>
                <button type="button" class="btn admin-btn-outline" id="resetColorsBtn" style="align-self:flex-end; font-size:.8rem;">Reset to Default Colors</button>
              </div>
            </div>

            <div style="margin-top:16px;">
              <button type="submit" class="btn dark" id="settingsSaveBtn">Save Settings</button>
              <span id="settingsSavedMsg" style="display:none; color:#3A7D52; font-size:.85rem; margin-left:10px;">Saved.</span>
            </div>
          </form>
        </div>

        <!-- ===== TAB: PARTNERS ===== -->
        <div class="admin-tab-panel" id="tab-partners" style="display:none;">
          <h2 style="font-size:1.2rem;">Partners Marquee</h2>
          <p style="font-size:.88rem; color:var(--muted);">Add or remove organizations shown in the scrolling partners strip on the homepage. Use an image URL for the logo, or leave blank to show the name as text.</p>

          <h3 style="font-size:.95rem; margin-top:18px;">Currently on the site</h3>
          <p style="font-size:.82rem; color:var(--muted);">These logos are embedded directly in the site file, so the image itself can't be swapped from here — but you can hide one from the marquee, or change its website link, without touching the file.</p>
<div id="partnerContactEditorBox" class="card" style="display:none; margin:10px 0 18px;"></div>
                    <div id="embeddedPartnersList" style="margin:10px 0 20px;"></div>

          <h3 style="font-size:.95rem;">Add a New Partner</h3>
          <form id="partnerForm" class="card" style="margin:16px 0;">
            <input type="hidden" id="partnerId">
            <label class="admin-label">Organization Name</label>
            <input type="text" id="partnerName" class="admin-input" placeholder="e.g. Yaldei">
            <label class="admin-label">Logo Image URL (optional)</label>
            <input type="text" id="partnerLogoUrl" class="admin-input" placeholder="https://example.com/logo.png">
            <div class="img-upload" data-img-upload="partnerLogoUrl"></div>
            <label class="admin-label">Website URL (optional — makes the logo clickable)</label>
            <input type="text" id="partnerLinkUrl" class="admin-input" placeholder="https://example.org">
            <div style="margin-top:14px; display:flex; gap:10px;">
              <button type="submit" class="btn dark" id="partnerSaveBtn">Save Partner</button>
              <button type="button" class="btn admin-btn-outline" id="partnerCancelBtn">Cancel Edit</button>
            </div>
          </form>

          <h3 style="font-size:.95rem;">Added via this admin panel</h3>
          <div id="partnersAdminList"></div>
        </div>

        <!-- ===== TAB: RESOURCE LINKS ===== -->
        <div class="admin-tab-panel" id="tab-resources" style="display:none;">
          <h2 style="font-size:1.2rem;">Add a Resource Link</h2>
          <p style="font-size:.88rem; color:var(--muted);">Add new links to the Community Resource Centre. New links appear at the end of the selected category, in both languages.</p>

          <form id="resourceForm" class="card" style="margin:16px 0;">
            <input type="hidden" id="resourceId">
            <label class="admin-label">Category</label>
            <select id="resourceCategory" class="admin-input"></select>
            <label class="admin-label">Link Title — English</label>
            <input type="text" id="resourceTitleEn" class="admin-input">
            <label class="admin-label">Link Title — French</label>
            <input type="text" id="resourceTitleFr" class="admin-input">
            <label class="admin-label">Description — English (recommended — shown when someone clicks this resource)</label>
            <input type="text" id="resourceDescEn" class="admin-input" placeholder="e.g. What this is and how to apply, in plain language">
            <label class="admin-label">Description — French</label>
            <input type="text" id="resourceDescFr" class="admin-input" placeholder="ex. Ce que c'est et comment faire la demande, en langage simple">
            <label class="admin-label">URL</label>
            <input type="text" id="resourceUrl" class="admin-input" placeholder="https://...">
            <div style="margin-top:14px; display:flex; gap:10px;">
              <button type="submit" class="btn dark" id="resourceSaveBtn">Save Link</button>
              <button type="button" class="btn admin-btn-outline" id="resourceCancelBtn">Cancel Edit</button>
            </div>
          </form>

          <div id="resourcesAdminList"></div>

          <h3 style="font-size:.95rem; margin-top:28px;">Existing Resources (edit or hide)</h3>
          <p style="font-size:.82rem; color:var(--muted);">These are the resources already built into the Resource Centre. You can edit their title, summary, and link, or hide one from the public site without deleting it.</p>
          <input type="text" id="existingResourceSearch" class="admin-input" placeholder="Search existing resources…" style="margin:10px 0;">
          <div id="existingResourcesList" style="max-height:480px; overflow-y:auto;"></div>
        </div>

        <!-- ===== TAB: FORWARD LINKS ===== -->
        <div class="admin-tab-panel" id="tab-forwardlinks" style="display:none;">
          <h2 style="font-size:1.2rem;">Forward Links</h2>
          <p style="font-size:.88rem; color:var(--muted);">Paste a destination and choose a short name. Your CJHQ link works as soon as you save it. A custom preview is collected and built in the background; this may take several hours.</p>
          <form id="forwardLinkForm" class="card" style="margin:16px 0;">
            <label class="admin-label" for="forwardLinkSlug">Short name</label>
            <input id="forwardLinkSlug" class="admin-input" type="text" required maxlength="61" pattern="[a-z0-9]+(-[a-z0-9]+)*" placeholder="e.g. plateau-november" autocapitalize="none" spellcheck="false" aria-describedby="forwardLinkHelp">
            <p id="forwardLinkHelp" style="font-size:.82rem;color:var(--muted);">Use lowercase letters, numbers and single hyphens. Names cannot be reused while the link exists.</p>
            <label class="admin-label" for="forwardLinkDestination">Destination URL</label>
            <input id="forwardLinkDestination" class="admin-input" type="url" required maxlength="4096" placeholder="https://...">
            <input type="hidden" id="forwardLinkEditId">
            <details style="margin:12px 0;"><summary>Preview details (optional overrides)</summary><p>Leave blank to collect automatically. If collection fails, enter the details here.</p>
            <label class="admin-label" for="forwardPreviewTitle">Preview title</label><input id="forwardPreviewTitle" class="admin-input" maxlength="180">
            <label class="admin-label" for="forwardPreviewDescription">Description</label><textarea id="forwardPreviewDescription" class="admin-input" maxlength="240"></textarea>
            <label class="admin-label" for="forwardPreviewImage">Image URL (optional)</label><input id="forwardPreviewImage" class="admin-input" type="url" maxlength="4096">
            </details><button type="button" class="admin-small-btn" id="forwardLinkCancelBtn" hidden>Cancel Edit</button>
            <button type="submit" class="btn dark" id="forwardLinkSaveBtn" style="margin-top:14px;">Save Link</button>
            <p id="forwardLinkResult" role="status" style="overflow-wrap:anywhere;"></p>
          </form>
          <p style="font-size:.82rem;color:var(--muted);">Recorded visits appear in Google Analytics under /go?l=your-name. Tracker blockers can prevent visits from being recorded. Do not use these public links for confidential destinations.</p>
          <div id="forwardLinksList" aria-live="polite"></div>
        </div>

        <!-- ===== TAB: CALENDAR ===== -->
        <div class="admin-tab-panel" id="tab-calendar" style="display:none;">
          <h2 style="font-size:1.2rem;">Community Calendar</h2>
          <p style="font-size:.88rem; color:var(--muted);">The full Jewish holiday calendar was removed from the public site for now, as agreed. This tab manages <strong>community events</strong> (dinners, fundraisers, closures, etc.) so the data is ready whenever the public calendar comes back — it just isn't displayed anywhere on the live site yet.</p>

          <form id="eventForm" class="card" style="margin:16px 0;">
            <input type="hidden" id="eventId">
            <label class="admin-label">Title — English</label>
            <input type="text" id="eventTitleEn" class="admin-input">
            <label class="admin-label">Title — French</label>
            <input type="text" id="eventTitleFr" class="admin-input">
            <label class="admin-label">Date</label>
            <input type="date" id="eventDate" class="admin-input">
            <div style="display:flex; gap:10px;">
              <div style="flex:1;"><label class="admin-label">Start Time (optional)</label><input type="time" id="eventStart" class="admin-input"></div>
              <div style="flex:1;"><label class="admin-label">End Time (optional)</label><input type="time" id="eventEnd" class="admin-input"></div>
            </div>
            <label class="admin-label">Location (optional)</label>
            <input type="text" id="eventLocation" class="admin-input">
            <label class="admin-label">Description — English</label>
            <textarea id="eventDescEn" rows="2" class="admin-input"></textarea>
            <label class="admin-label">Description — French</label>
            <textarea id="eventDescFr" rows="2" class="admin-input"></textarea>
            <label class="admin-label">Link (optional)</label>
            <input type="text" id="eventLink" class="admin-input" placeholder="https://...">
            <div style="margin-top:14px; display:flex; gap:10px;">
              <button type="submit" class="btn dark" id="eventSaveBtn">Save Event</button>
              <button type="button" class="btn admin-btn-outline" id="eventCancelBtn">Cancel Edit</button>
            </div>
          </form>

          <div id="eventsAdminList"></div>
        </div>

        <!-- ===== TAB: LINK AUDIT ===== -->
        <div class="admin-tab-panel" id="tab-linkaudit" style="display:none;">
          <h2 style="font-size:1.2rem;">Monthly Link Audit</h2>
          <p style="font-size:.88rem; color:var(--muted);">
            On the 1st of every month an automatic check visits every link the site sends people to and confirms it still loads. It never edits anything; it only lists what a person should look at here.
          </p>

          <h3 style="font-size:.95rem; margin-top:18px;">Link check results</h3>
          <div id="linkCheckSummary" style="font-size:.88rem;"></div>
          <div id="linkCheckBroken" style="margin-top:10px;"></div>
          <details id="linkCheckUnsureWrap" style="margin-top:10px; display:none;">
            <summary style="cursor:pointer; font-size:.88rem;">Could not confirm (<span id="linkCheckUnsureCount">0</span>) - usually a site blocking automatic visits; click to check by hand</summary>
            <div id="linkCheckUnsure" style="margin-top:8px;"></div>
          </details>

          <h3 style="font-size:.95rem; margin-top:26px;">Instruction comparison (AI)</h3>
          <p style="font-size:.82rem; color:var(--muted);">Once a month an automatic check reads each official page and compares it against the instructions we publish, using AI. Anything that looks out of date appears under Flagged Items below. Run "Sync Current Resources to Backend" after editing resources so the check compares against the latest text.</p>
          <div style="display:flex; gap:10px; flex-wrap:wrap; margin:10px 0 4px;">
            <button class="btn dark" id="aiCheckRunBtn" type="button">Run instruction check now</button>
          </div>
          <div id="aiCheckStatus" style="font-size:.85rem; color:var(--muted); margin-bottom:6px;"></div>
          <div id="linkAuditSetupWarning" class="notice" style="display:none; margin:16px 0; background:#FBF3DD; border-color:#B4881A;">
            <strong>Not connected.</strong> The admin panel could not reach the database, so saved flags can't load right now. Reload the page to try again.
          </div>

          <div style="display:flex; gap:10px; flex-wrap:wrap; margin:16px 0;">
            <button class="btn dark" id="syncResourcesBtn" type="button">Sync Current Resources to Backend</button>
            <button class="btn admin-btn-outline" id="refreshAuditBtn" type="button">Refresh Results</button>
          </div>
          <p style="font-size:.78rem; color:var(--muted);">Run "Sync" once now, and again any time you add or edit resources — it tells the monthly checker what to compare against.</p>

          <h3 style="font-size:.95rem; margin-top:20px;">Flagged Items</h3>
          <div id="linkAuditList"></div>

          <h3 style="font-size:.95rem; margin-top:28px;">Visitor-Reported Issues</h3>
          <p style="font-size:.82rem; color:var(--muted);">Broken links visitors ran into (with a "Report" button click) and unexpected site errors, captured automatically.</p>
          <div id="errorReportsList"></div>
        </div>

        <!-- ===== TAB: MESSAGES ===== -->
        <!-- ===== TAB: ANALYTICS =====
             Read-only. Numbers come from Google Analytics 4 (and Microsoft
             Clarity) through the analyticssummary Cloud Function, which only
             answers signed-in staff. Nothing here writes anything. -->
        <div class="admin-tab-panel" id="tab-analytics" style="display:none;">
          <h2 class="adm-h2">Analytics</h2>
          <p class="adm-sub">Who visits the site, which pages they read, how long they stay and what they click. Updated about every 10 minutes.</p>
          <div style="display:flex; gap:8px; align-items:center; flex-wrap:wrap; margin:10px 0 16px;">
            <label for="anaDays" style="font-size:.86rem;">Period</label>
            <select id="anaDays" style="padding:6px 8px;">
              <option value="24h">Last 24 hours</option>
              <option value="today">Today</option>
              <option value="yesterday">Yesterday</option>
              <option value="7">Last 7 days</option>
              <option value="28" selected>Last 28 days</option>
              <option value="90">Last 90 days</option>
              <option value="custom">Custom dates&hellip;</option>
            </select>
            <span id="anaCustom" style="display:none; gap:6px; align-items:center;">
              <input type="date" id="anaStart" aria-label="From" style="padding:5px 6px;">
              <span style="font-size:.86rem;">to</span>
              <input type="date" id="anaEnd" aria-label="To" style="padding:5px 6px;">
              <button class="admin-small-btn" id="anaApply" type="button">Show</button>
            </span>
            <button class="admin-small-btn" id="anaRefresh" type="button">Refresh</button>
            <span id="anaStatus" class="adm-muted" style="font-size:.82rem;"></span>
          </div>
          <div class="ana-actions" style="display:flex; gap:8px; flex-wrap:wrap; margin:-6px 0 16px;">
            <button class="admin-small-btn" id="anaPrint" type="button">Print / Save as PDF</button>
            <button class="admin-small-btn" id="anaCsv" type="button">Download spreadsheet (CSV)</button>
            <button class="admin-small-btn" id="anaShare" type="button">Share</button>
            <span id="anaExportMsg" class="adm-muted" style="font-size:.82rem;"></span>
          </div>
          <div id="anaPrintHead" class="ana-print-head"></div>
          <div id="anaBody"><p class="adm-muted">Loading&hellip;</p></div>

          <section class="ana-links-box" style="border-top:1px solid var(--line); margin-top:24px; padding-top:16px;">
            <h3 style="font-size:1rem; margin:0 0 4px;">Tracking links</h3>
            <p class="adm-sub" style="margin:0 0 10px;">Make a separate link for each person, group or platform. Everyone lands on the same page; the Analytics card "Visits by tracking link" shows how many came through each one.</p>
            <div style="display:flex; gap:8px; flex-wrap:wrap; align-items:center;">
              <label for="trkPage" style="font-size:.86rem;">Page</label>
              <input id="trkPage" list="trkPageList" placeholder="/uci" style="padding:6px 8px; width:170px;">
              <datalist id="trkPageList"></datalist>
              <label for="trkLabel" style="font-size:.86rem;">Name / platform</label>
              <input id="trkLabel" placeholder="facebook, yossi, whatsapp-group" maxlength="40" style="padding:6px 8px; width:220px;">
              <button class="admin-small-btn" id="trkMake" type="button">Make link</button>
              <span id="trkMsg" class="adm-muted" style="font-size:.82rem;"></span>
            </div>
            <div id="trkList" style="margin-top:12px;"></div>
          </section>
        </div>

        <div class="admin-tab-panel" id="tab-messages" style="display:none;">
          <h2 style="font-size:1.2rem;">Contact Form Messages</h2>
          <p style="font-size:.88rem; color:var(--muted);">
            A copy of every contact form submission, saved here independently of Formspree — so you have a
            backup and a searchable history even if an email gets missed or filtered.
          </p>
          <input type="text" id="messagesSearch" class="admin-input" placeholder="Search messages…" style="margin:12px 0;">
          <div id="messagesList"></div>
        </div>

        <!-- ================= Ask CJHQ (admin test mode) =================
             Lives inside the existing admin panel so it inherits the existing
             Firebase Auth gate and staff allowlist. Nothing here is reachable
             from the public site: this markup ships only in admin.html. -->
        <div class="admin-tab-panel" id="tab-askcjhq" style="display:none;">
          <div class="ask-banner" role="status">
            <strong>ADMIN TEST MODE — NOT PUBLIC.</strong>
            Ask CJHQ is not launched. There is no public Ask page or navigation. Staff sign-in is required to use this panel.
          </div>

          <style>#tab-askcjhq [hidden]{display:none!important;}#tab-askcjhq .ask-msg{overflow-wrap:anywhere;}#tab-askcjhq .ask-input-row .admin-input{min-width:0}</style>
          <h2 class="ask-title">Ask CJHQ</h2>
          <p class="ask-sub">Your Jewish Community Assistant</p>

          <div class="ask-status" id="askBackendStatus"></div>
          <p class="ask-help" id="askScope">Name the topic in each question. Follow-up pronouns are not resolved. Answers use existing CJHQ records, not live service updates. Questions stay in this tab only and are cleared on reload.</p>
          <div id="askRequestStatus" role="status" aria-live="polite"></div>

          <div class="ask-shell">
            <div class="ask-log" id="askLog" role="log" aria-live="polite" aria-label="Conversation"></div>

  
            <form class="ask-input-row" id="askForm">
              <label class="visually-hidden" for="askInput">What can I help you with?</label>
              <input type="text" id="askInput" class="admin-input" autocomplete="off" maxlength="2000" aria-describedby="askScope askRequestStatus"
                     placeholder="What can I help you with?">
              <button type="submit" class="btn dark" id="askSend">Send</button>
            </form>

            <div class="ask-actions">
              <button type="button" class="btn admin-btn-outline" id="askNew">New Conversation</button>
              <button type="button" class="btn admin-btn-outline" id="askClear">Clear</button>
              <button type="button" class="btn admin-btn-outline" id="askRetry" hidden>Retry Last Question</button>
              <button type="button" class="btn admin-btn-outline" id="askCopy" disabled>Copy Response</button>
              <button type="button" class="btn admin-btn-outline" id="askToggleSources" aria-pressed="true">Hide Sources</button>
            </div>
          </div>

          <!-- ============ Language Review bench ============
               Runs a fixed set of questions across English, French, Hebrew and
               Yiddish and lays the results out for a human reviewer. Nothing
               here is stored: results live in the page for the session only,
               the same as the conversation above. -->
          <h3 class="ask-h3">Language Review</h3>
          <p class="ask-help">
            Runs the standard question set in all four languages and shows what the assistant
            actually answers. The Yiddish has not been checked by a native speaker &mdash; this is
            where to read it. Use <b>Copy for reviewer</b> to send the Yiddish rows to someone fluent.
          </p>
          <div class="ask-actions" style="margin-bottom:10px;">
            <button type="button" class="btn dark" id="langBenchRun">Run Language Review</button>
            <button type="button" class="btn admin-btn-outline" id="langBenchRunAI">Run with AI phrasing</button>
            <button type="button" class="btn admin-btn-outline" id="langBenchCopy">Copy for reviewer</button>
            <button type="button" class="btn admin-btn-outline" id="langBenchClear">Clear</button>
          </div>
          <div class="ask-status" id="langBenchStatus">Not run yet.</div>
          <div id="langBenchResults"></div>

          <h3 class="ask-h3">Knowledge Sources</h3>
          <p class="ask-help">
            Source planning registry, stored in Firestore. Editing this list does not change the engine
            or connect a live service. The engine uses the bundled CJHQ resource records and structured handlers.
          </p>
          <div id="askSourcesList"></div>
          <button type="button" class="btn admin-btn-outline" id="askAddSource" style="margin-top:10px;">Add Source</button>
          <button type="button" class="btn admin-btn-outline" id="askSeedSources" style="margin-top:10px;">Load Default Sources</button>
        </div>

        <!-- ============ Publishing / public visibility ============
             Controls whether a built-but-unreviewed section is visible to the
             public. Default hidden; publishing is always a deliberate act. -->
        <div class="admin-tab-panel" id="tab-visibility" style="display:none;">
          <h2 class="ask-title">Publishing</h2>
          <p class="ask-sub">Control what the public can see</p>
          <p class="ask-help">
            Sections listed here are built but not automatically public. Content and visibility are
            separate: editing a section never publishes it. Publishing is always a deliberate action,
            and it is recorded.
          </p>
          <div id="visibilityList"></div>
        </div>

        <!-- ============ Staff access ============
             Who may sign in to this panel. Two sources: a short list written
             into the Firestore security rules (shown here as Built-in, and
             changeable only in the Firebase console), and the `staff`
             collection, which this tab manages. -->
        <div class="admin-tab-panel" id="tab-staff" style="display:none;">
          <h2 style="font-size:1.2rem;">Staff Access</h2>
          <p style="font-size:.88rem; color:var(--muted);">
            Everyone who can sign in to this admin panel. Adding an address here lets that person
            sign in with Google using that exact address &mdash; they do not need an invitation email,
            and nothing is sent to them. Tell them yourself that they now have access.
          </p>

          <p id="staffBuiltInNote" style="display:none; font-size:.84rem; color:var(--muted); border-left:3px solid var(--line); padding-left:12px; margin:16px 0;">
            Built-in accounts appear in this list the first time each one signs in after this update.
            One that is missing still has full access &mdash; it just has not signed in yet.
          </p>

          <div id="staffList" style="margin-top:8px;"></div>

          <h3 style="font-size:.95rem; margin-top:28px;">Add someone</h3>
          <p style="font-size:.82rem; color:var(--muted);">
            Use the exact address they sign in to Google with. Access is granted to that address only.
          </p>
          <form id="staffAddForm" class="card" style="margin:12px 0;">
            <label class="admin-label" for="staffAddEmail">Email address</label>
            <input type="email" id="staffAddEmail" class="admin-input" required
                   autocomplete="off" spellcheck="false" placeholder="name@example.com">
            <button class="btn" type="submit" style="margin-top:8px;">Add</button>
          </form>
          <p id="staffAddMsg" style="font-size:.84rem; margin-top:10px; display:none;"></p>

          <div style="border-top:1px solid var(--line); margin-top:28px; padding-top:16px;">
            <p style="font-size:.82rem; color:var(--muted);">
              <strong>Built-in accounts</strong> are written into the database security rules. They are the
              recovery path if this list is ever emptied by mistake, so they cannot be removed from here.
              To change them, edit the rules in the Firebase console.
            </p>
          </div>
        </div>

        </div><!-- /.adm-main -->
        </div><!-- /.adm-shell -->
      </div>
    </div>
  </section>
</div>