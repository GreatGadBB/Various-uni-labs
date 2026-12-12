import Country from "./country"
export default class CManager{
    constructor(){
        this.countries=[]
    }
    addCountry(name,code){
        const country=new Country(name,code);
        this.countries.push(country)
        return country;
    }
    getCountry(code){
        return this.countries.find(c=>c.code===code)
    }
    getCountryAll(){
        return this.countries;
    }
}