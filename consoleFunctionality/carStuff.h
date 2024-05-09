//
// Created by sondr on 07/05/2024.
//

#ifndef PROSJEKT_CARSTUFF_H
#define PROSJEKT_CARSTUFF_H

class Car {
private:
    std::string Vin;
    std::string CarBrand;
    std::string CarModel;
    std::string CarType;
    std::string FuelType;
    int KM;
    std::string RegNr;

public:
    Car(std::string vin, std::string brand, std::string model, std::string type, std::string fuel, int km, std::string regNr);

    std::string getVin() const;
    std::string getCarBrand() const;
    std::string getCarModel() const;
    std::string getCarType() const;
    std::string getFuelType() const;
    int getKM() const;
    std::string getRegNr() const;

    void setKM(int km);

    void printAttributes() const;
};




void addCars();

void editCars();

void removeCars();

#endif //PROSJEKT_CARSTUFF_H
