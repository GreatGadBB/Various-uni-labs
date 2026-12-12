export default class Country{
    constructor(name,code){
        this.name=name;
        this.code=code;
        this.attributes=[];
    }
    addAttribute(name,value){
        this.attributes.push({name,value});
    }
    editAttribute(name,value){
        const attribute=this.attributes.find(atr=>atr.name===name)
        if(attribute){
            attribute.value=value;
        }
    }
    removeAttribute(name){
        this.attributes=this.attributes.filter(atr=>atr.name!==name);
    }
}