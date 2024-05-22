//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_CARSTUFF_H
#define PROSJEKT_CARSTUFF_H

using namespace std;

class Car {
private:
    string VIN;
    string CarBrand;
    string CarModel;
    string CarType;
    string FuelType;
    int KM;
    string RegNr;

public:
    Car(
        string vin = "",
        string brand = "",
        string model = "",
        string type = "",
        string fuel = "",
        int km = -1,
        string regNr = ""
                );

    //getters
    string getVIN() const;
    string getCarBrand() const;
    string getCarModel() const;
    string getCarType() const;
    string getFuelType() const;
    int getKM() const;
    string getRegNr() const;

    //setters
    void setVIN(string vin = "");
    void setCarBrand(string brand = "");
    void setCarModel(string model = "");
    void setCarType(string type = "");
    void setFuelType(string type = "");
    void setKM(int KM = -1);
    void setRegNr(string regnr = "");


    //not implemented
    void getAttributesFromSQL();

    void printAttributes() const;

};






#endif //PROSJEKT_CARSTUFF_H
