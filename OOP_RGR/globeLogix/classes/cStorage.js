export default class CStorage {
    save(countries){
        const data=countries.map(c=>({
            name:c.name,
            code:c.code,
            attributes:c.attributes
        }));
        localStorage.setItem("countries",JSON.stringify(data));
    }
    load(){
        const data=localStorage.getItem("countries");
        if(!data){
            return [];
        }
        return JSON.parse(data);
    }
}