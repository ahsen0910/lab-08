
#include <iostream>
using namespace std;

class User;

class Device {
protected:
    string DeviceID;
    string DeviceType;
    double PowerRating;
    bool Status;

public:
    Device(string Id, string Type, double Power) : DeviceID(Id), DeviceType(Type), PowerRating(Power), Status(false) {}

    virtual void TurnOn() = 0;
    virtual void TurnOff() = 0;
    virtual double CalculatePowerUsage(int Hours) = 0;

    string GetType() {
        return DeviceType;
    }
};

class Light : public Device {
public:
    Light(string Id, string Type, double Power) : Device(Id, Type, Power) {}

    void TurnOn() {
        Status = true;
        cout << DeviceType << " [ID: " << DeviceID << "] turned ON." << endl;
    }

    void TurnOff() {
        Status = false;
        cout << DeviceType << " ID: " << DeviceID << " turned off" << endl;
    }

    double CalculatePowerUsage(int Hours) {
        return PowerRating * Hours;
    }
};

class Fan : public Device {
    int SpeedFactor;

public:
    Fan(string Id, string Type, double Power, int Speed) : Device(Id, Type, Power) {
        SpeedFactor = Speed;
    }

    void TurnOn() {
        Status = true;
        cout << DeviceType << " ID: " << DeviceID << " turned ON at Speed " << SpeedFactor << "." << endl;
    }

    void TurnOff() {
        Status = false;
        cout << DeviceType << " ID: " << DeviceID << " turned OFF." << endl;
    }

    double CalculatePowerUsage(int Hours) {
        return PowerRating * Hours * SpeedFactor;
    }
};

class AirConditioner : public Device {
    int DesiredTemp;

public:
    AirConditioner(string Id, string Type, double Power, int Temp) : Device(Id, Type, Power), DesiredTemp(Temp) {}

    void TurnOn() {
        Status = true;
        cout << DeviceType << " ID: " << DeviceID << " turned ON. Cooling to " << DesiredTemp << "C." << endl;
    }

    void TurnOff() {
        Status = false;
        cout << DeviceType << " ID: " << DeviceID << " turned OFF." << endl;
    }

    double CalculatePowerUsage(int Hours) {
        int CurrentTemp = 40;
        return PowerRating * Hours * (1 - (CurrentTemp - DesiredTemp) / 100.0);
    }
};

class MaintenanceTool;

class SecuritySystem : public Device {
    string Logs;

public:
    SecuritySystem(string Id, string Type, double Power) : Device(Id, Type, Power) {
        Logs = "Intrusion Detected at 3:00 AM.....System Reset Required";
    }

    void TurnOn() {
        Status = true;
        cout << DeviceType << " ID: " << DeviceID << " activated." << endl;
    }

    void TurnOff() {
        cout << "Unauthorized attempt to turn OFF Security System." << endl;
    }

    double CalculatePowerUsage(int Hours) {
        return PowerRating * Hours;
    }

    friend void AccessSecurityLogs(User&, SecuritySystem&);
    friend class MaintenanceTool;
};

class User {
    string UserID;
    string Role;
    int AccessLevel;

public:
    User(string Id, string R, int A) : UserID(Id), Role(R), AccessLevel(A) {}

    int GetAccessLevel() {
        return AccessLevel;
    }

    string GetID() {
        return UserID;
    }

    void ViewAccessibleDevices(Light& L, Fan& F, AirConditioner& AC) {
        cout << "User: " << UserID << " - Accessible Devices:" << endl;
        cout<< L.GetType() << endl;
        cout <<  F.GetType() << endl;
        cout << AC.GetType() << endl;
    }

    void AccessSecurityLogs(SecuritySystem& S) {
        ::AccessSecurityLogs(*this, S);
    }
};

void AccessSecurityLogs(User& U, SecuritySystem& S) {
    if (U.GetAccessLevel() == 2) {
        cout << "User: " << U.GetID() << " Security Logs Accessed:" << endl;
        cout << "- Intrusion Detected at 3:00 AM" << endl;
        cout << "- System Reset Required" << endl;
    } else {
        cout << "Access Denied" << endl;
    }
}

class MaintenanceTool {
public:
    void ResetSystem(User& U, SecuritySystem& S) {
        if (U.GetAccessLevel() == 2) {
            cout << "Security System Reset Successfully." << endl;
        } else {
            cout << "Unauthorized Access." << endl;
        }
    }
};

int main() {
    User user1("U001", "Regular User", 1);
    User user2("U002", "Maintenance Staff", 2);

    Light light1("L001", "LED Light", 10);
    Fan fan1("F001", "Ceiling Fan", 75, 1);
    AirConditioner ac1("AC001", "Split AC", 1500, 25);
    SecuritySystem secSys1("S001", "Home Alarm", 100);

    light1.TurnOn();
    fan1.TurnOn();
    ac1.TurnOn();
    secSys1.TurnOn();

    cout << "Power Consumption:" << endl;
    cout << "LED Light: " << light1.CalculatePowerUsage(5) << " Watts" << endl;
    cout << "Ceiling Fan: " << fan1.CalculatePowerUsage(3) << " Watts" << endl;
    cout << "Split AC: " << ac1.CalculatePowerUsage(6) << " Watts" << endl;
    cout << "Security System: " << secSys1.CalculatePowerUsage(24) << " Watts (Includes security checks)" << endl;

    user1.ViewAccessibleDevices(light1, fan1, ac1);
    user2.AccessSecurityLogs(secSys1);

    return 0;
}
