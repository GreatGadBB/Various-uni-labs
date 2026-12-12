import "./style.css";
import Globe from "globe.gl";
import CManager from "./classes/cManager";
import CStorage from "./classes/cStorage";
const globe=Globe()(document.getElementById("globe"));
const manager=new CManager();
const storage=new CStorage();
let selectedC=null;
globe
    .globeImageUrl("https://unpkg.com/three-globe/example/img/earth-blue-marble.jpg")
    .backgroundImageUrl("https://unpkg.com/three-globe/example/img/night-sky.png")
    .showAtmosphere(true)
    .atmosphereColor("#3976b6")
    .atmosphereAltitude(0.25);
const atr={
    panel:document.getElementById("cPanel"),
    cName:document.getElementById("cName"),
    cCode:document.getElementById("cCode"),
    cAtr:document.getElementById("attributes"),
    fAtr:document.getElementById("attributesF"),
    fName:document.getElementById("attributeName"),
    fVal:document.getElementById("attributeValue")
}
console.log(atr);
const getCC=(f)=>{
    return f.properties.ISO_A3!=="-99"?f.properties.ISO_A3:f.properties.ADM0_A3;
}
const displayC=(c)=>{
    selectedC=c;
    atr.cName.textContent=c.name;
    atr.cCode.textContent=c.code;
    atr.cAtr.replaceChildren();
    if(c.attributes.length===0) {
        atr.cAtr.textContent="No custom attributes";
    }else{
        c.attributes.forEach(attr=>{
            const block=document.createElement("div");
            const element=document.createElement("p");
            element.textContent=`${attr.name}: ${attr.value}`;
            const edit=document.createElement("button");
            edit.textContent="Edit"
            edit.addEventListener("click",()=>{
                const newValue=prompt("Enter new value:",attr.value);
                if(newValue===null||!newValue.trim()) return;
                c.editAttribute(attr.name,newValue.trim());
                storage.save(manager.getCountryAll());
                displayC(c);
            });
            const del=document.createElement("button");
            del.textContent="Remove";
            del.addEventListener("click",()=>{
                if(!confirm(`Remove ${attr.name}?`)) return;
                c.removeAttribute(attr.name);
                storage.save(manager.getCountryAll());
                displayC(c);
            })
            block.append(element,edit,del);
            atr.cAtr.appendChild(block);
        });
    }
    atr.panel.style.display="block"
}
const countries=async()=>{
    try{
        const res=await fetch("/globeLogix/data/geo.geojson");
        if(!res.ok) throw new Error("No geojson?");
        const data=await res.json();
        const savedCs=storage.load();
        data.features.forEach(f=>{
            const name=f.properties.ADMIN;
            const code=getCC(f);
            const country=manager.addCountry(name,code);
            const savedC=savedCs.find(c=>c.code===code);
            if(savedC) country.attributes=savedC.attributes;
        });
        globe
            .polygonsData(data.features)
            .polygonLabel(c=>c.properties.ADMIN)
            .polygonCapColor(()=>"rgba(30,110,170,0.25)")
            .polygonSideColor(()=>"rgba(40,120,180,0.1)")
            .polygonStrokeColor(()=>"#4a9bd5")
            .polygonAltitude(0.005)
            .onPolygonClick(f=>{
                const code=getCC(f);
                const country=manager.getCountry(code);
                if(country){
                    displayC(country);
                }
            })
            .onPolygonHover(country=>{
                document.body.style.cursor=country?"pointer":"default";
            });
    }catch(error){
        console.error("gegagedigedagedago",error);
    };
}
document.getElementById("closePanel").addEventListener("click",()=>{
    atr.panel.style.display="none";
    selectedC=null;
});
atr.fAtr.addEventListener("submit",event=>{
    event.preventDefault();
    if(!selectedC) return;
    const name=atr.fName.value.trim();
    const value=atr.fVal.value.trim();
    if(!name||!value) return;
    if(selectedC.attributes.some(atr=>atr.name.toLowerCase()===name.toLowerCase())){
        console.log("Attr exists with same name");
        return;
    }
    selectedC.addAttribute(name,value);
    storage.save(manager.getCountryAll());
    atr.fName.value="";
    atr.fVal.value="";
    displayC(selectedC);
})
countries();