#include <iostream>
#include <vector>
#include <mutex>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <atomic>

using namespace std;

class Dato {
public:
    float longitudine;
    float latitudine;
    float altitudine;
    int id_del_drone;

    Dato(float lon, float lat, float alt, int id) : longitudine(lon), latitudine(lat), altitudine(alt), id_del_drone(id)
    {}
};

vector<Dato> lista_dati;
mutex mtx;
atomic<int> droni_attivi(0);

void drone(int id) {
    droni_attivi++;

    for (int i = 0; i < 10; ++i) {
        float lon = (float)(rand() % 10001) / 100.0f; // Range 0-100
        float lat = (float)(rand() % 10001) / 100.0f;
        float alt = (float)(rand() % 10001) / 100.0f;

        Dato nuovo_dato(lon, lat, alt, id);

        mtx.lock();
        lista_dati.push_back(nuovo_dato);
        mtx.unlock();
        
        this_thread::sleep_for(chrono::milliseconds(200));
    }
    
    droni_attivi--;
}

void gestore() {
    size_t ultimo_letto = 0;
    
    this_thread::sleep_for(chrono::milliseconds(50));

    cout << "Avvio Thread Gestore" << endl;
    cout << "ID_Drone Longitudine Latitudine Altitudine" << endl;

    while (droni_attivi > 0 || ultimo_letto < lista_dati.size()) {
        vector<Dato> dati_da_stampare;
        
        mtx.lock();
        while (ultimo_letto < lista_dati.size()) {
            dati_da_stampare.push_back(lista_dati[ultimo_letto]);
            ultimo_letto++;
        }
        mtx.unlock();

        for (size_t i = 0; i < dati_da_stampare.size(); ++i) {
            Dato d = dati_da_stampare[i];
            cout << d.id_del_drone << " " << d.longitudine << " " << d.latitudine << " " << d.altitudine << endl;
        }

        this_thread::sleep_for(chrono::milliseconds(100));
    }
    cout << "Gestore ha terminato" << endl;
}

int main() {
    srand(time(0));
    cout << "Avvio simulazione" << endl;

    thread t_gestore(gestore);
    thread drone1(drone, 1);
    thread drone2(drone, 2);
    thread drone3(drone, 3);
    thread drone4(drone, 4);
    thread drone5(drone, 5);
    thread drone6(drone, 6);
    thread drone7(drone, 7);
    thread drone8(drone, 8);

    drone1.join();
    drone2.join();
    drone3.join();
    drone4.join();
    drone5.join();
    drone6.join();
    drone7.join();
    drone8.join();
    t_gestore.join();

    cout << "Fine simulazione" << endl;
    return 0;
}