#include "linked_list.h"
#include "csv_loader.h"
#include "csv_writer.h"
#include "search.h"
#include "sorter.h"
#include "scoring.h"
#include "m1.h"
#include "m2.h"
#include "menu.h"
#include "stack.h"
#include "utils.h"
#include <iostream>
#include <fstream>
#include <cassert>
#include <string>
#include <vector>
#include <iomanip>

static Candidate makeCandidate(const std::string& id, const std::string& nama, double hasil, double kualitas,
                               int freq, double air, double pupuk, double tk) {
    Candidate c;
    c.id = id;
    c.nama = nama;
    c.periode = "2026-P1";
    c.areaHa = 1.0;
    c.hasilPanenKgPerHa = hasil;
    c.kualitas = kualitas;
    c.frekuensiPanen = freq;
    c.totalHasilKg = hasil * c.areaHa;
    c.volumeAirM3 = c.totalHasilKg / air;
    c.pupukKg = c.totalHasilKg / pupuk;
    c.jamOrang = c.totalHasilKg / tk;
    c.efisiensiAir = air;
    c.efisiensiPupuk = pupuk;
    c.efisiensiTenagaKerja = tk;
    c.status = RecordStatus::VALID;
    c.statusReason = "";
    return c;
}

static int runSelfTest() {
    int passed = 0;
    int failed = 0;

    auto expect = [&](bool cond, const std::string& name) {
        if (cond) {
            std::cout << "[PASS] " << name << "\n";
            ++passed;
        } else {
            std::cout << "[FAIL] " << name << "\n";
            ++failed;
        }
    };

    // 1. empty list
    {
        LinkedList list;
        expect(list.isEmpty(), "list kosong: isEmpty true");
        expect(list.count() == 0, "list kosong: count 0");
        expect(list.findById("X") == nullptr, "list kosong: find returns nullptr");
        expect(list.deleteById("X") == false, "list kosong: delete returns false");
    }

    // 2. single node insert/find/update/delete
    {
        LinkedList list;
        Candidate a = makeCandidate("T001", "Tes Satu", 5000, 80, 2, 10, 30, 50);
        expect(list.insertBack(a) == true, "single: insertBack ok");
        expect(list.count() == 1, "single: count 1");
        expect(list.isEmpty() == false, "single: not empty");
        Node* found = list.findById("T001");
        expect(found != nullptr && found->data.nama == "Tes Satu", "single: findById found");
        Candidate a2 = a;
        a2.nama = "Tes Satu Update";
        expect(list.updateById("T001", a2) == true, "single: update ok");
        Node* found2 = list.findById("T001");
        expect(found2 != nullptr && found2->data.nama == "Tes Satu Update", "single: update reflected");
        expect(list.deleteById("T001") == true, "single: delete ok");
        expect(list.isEmpty() == true, "single: empty after delete");
    }

    // 3. multiple nodes, delete positions, duplicate, not found
    {
        LinkedList list;
        Candidate a = makeCandidate("A01", "A", 4000, 70, 2, 8, 20, 40);
        Candidate b = makeCandidate("B02", "B", 5000, 75, 3, 9, 25, 45);
        Candidate c = makeCandidate("C03", "C", 6000, 80, 3, 10, 30, 50);
        Candidate d = makeCandidate("D04", "D", 7000, 85, 4, 11, 35, 55);
        expect(list.insertBack(a), "multi: insert A");
        expect(list.insertBack(b), "multi: insert B");
        expect(list.insertBack(c), "multi: insert C");
        expect(list.insertBack(d), "multi: insert D");
        expect(list.count() == 4, "multi: count 4");

        // duplicate
        expect(list.insertBack(a) == false, "multi: duplicate ID rejected");
        expect(list.count() == 4, "multi: count still 4 after duplicate");

        // not found
        expect(list.findById("Z99") == nullptr, "multi: find not found");
        expect(list.updateById("Z99", a) == false, "multi: update not found");
        expect(list.deleteById("Z99") == false, "multi: delete not found");

        // delete head
        expect(list.deleteById("A01") == true, "multi: delete head");
        expect(list.findById("A01") == nullptr, "multi: head gone");
        expect(list.count() == 3, "multi: count 3 after head delete");

        // delete middle
        expect(list.deleteById("C03") == true, "multi: delete middle");
        expect(list.findById("C03") == nullptr, "multi: middle gone");
        expect(list.count() == 2, "multi: count 2 after middle delete");

        // delete tail
        expect(list.deleteById("D04") == true, "multi: delete tail");
        expect(list.findById("D04") == nullptr, "multi: tail gone");
        expect(list.count() == 1, "multi: count 1 after tail delete");

        // remaining is B02
        Node* rem = list.findById("B02");
        expect(rem != nullptr && rem->data.nama == "B", "multi: remaining node correct");
    }

    // 4. delete all positions resulting empty
    {
        LinkedList list;
        list.insertBack(makeCandidate("X1", "X1", 3000, 60, 1, 7, 18, 35));
        list.insertBack(makeCandidate("X2", "X2", 3100, 61, 1, 7, 18, 35));
        list.insertBack(makeCandidate("X3", "X3", 3200, 62, 1, 7, 18, 35));
        expect(list.deleteById("X1"), "delall: delete head X1");
        expect(list.deleteById("X2"), "delall: delete now-head X2");
        expect(list.deleteById("X3"), "delall: delete last X3");
        expect(list.isEmpty() && list.count() == 0, "delall: list empty");
    }

    // 5. clear
    {
        LinkedList list;
        for (int i = 0; i < 5; ++i) {
            list.insertBack(makeCandidate("C" + std::to_string(i), "N", 4000+i, 70, 2, 8, 20, 40));
        }
        expect(list.count() == 5, "clear: count 5 before clear");
        list.clear();
        expect(list.count() == 0 && list.isEmpty(), "clear: empty after clear");
        // safe to clear again
        list.clear();
        expect(list.count() == 0, "clear: double clear safe");
    }

    // 6. load CSV (30 records)
    {
        LinkedList list;
        LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", list);
        expect(lr.ok, "csv: load ok");
        expect(lr.totalRows == 30, "csv: totalRows == 30");
        expect(lr.loadedRows == 30, "csv: loadedRows == 30");
        expect(list.count() == 30, "csv: list count == 30");
        Node* first = list.findById("L001");
        Node* last = list.findById("L030");
        expect(first != nullptr, "csv: find L001");
        expect(last != nullptr, "csv: find L030");
        expect(list.findById("L999") == nullptr, "csv: L999 not found");
    }

    // 7. CSV parse error reporting (bad file)
    {
        LinkedList list;
        LoadResult lr = loadCsvToList("data/no_such_file.csv", list);
        expect(!lr.ok, "csv missing: load fails");
        expect(!lr.errorMessage.empty(), "csv missing: has error message");
    }

    // 8. CSV malformed line -> report row, no partial insert
    {
        // create a temp bad csv
        const std::string badPath = "/tmp/bad_k05.csv";
        {
            std::ofstream out(badPath);
            out << "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,efisiensi_air,efisiensi_pupuk,efisiensi_tenaga_kerja,status,data_origin,seed\n";
            out << "X001,X Satu,2026-P1,1.00,5000.00,80.00,2,5000.00,500.00,200.00,100.00,10.00,25.00,50.00,VALID,SYNTHETIC,42\n";
            out << "X002,X Dua,2026-P1,1.00,BAD,80.00,2,5000.00,500.00,200.00,100.00,10.00,25.00,50.00,VALID,SYNTHETIC,42\n";
        }
        LinkedList list;
        // preload one item to ensure we don't corrupt existing list on failure commit path
        // (loadCsvToList commits only after full parse; so existing list remains unchanged on parse error)
        list.insertBack(makeCandidate("KEEP", "Keep", 4000, 70, 2, 8, 20, 40));
        LoadResult lr = loadCsvToList(badPath, list);
        expect(!lr.ok, "csv bad: load fails");
        expect(lr.errorRow == 3, "csv bad: errorRow is line 3");
        expect(list.count() == 1 && list.findById("KEEP") != nullptr, "csv bad: existing list not corrupted");
        expect(list.findById("X001") == nullptr, "csv bad: no partial insert");
    }

    // 9. update changing to duplicate ID rejected
    {
        LinkedList list;
        list.insertBack(makeCandidate("A01", "A", 4000, 70, 2, 8, 20, 40));
        list.insertBack(makeCandidate("B02", "B", 5000, 75, 2, 8, 20, 40));
        Candidate dup = makeCandidate("A01", "B", 5000, 75, 2, 8, 20, 40); // try rename B02 -> A01
        expect(list.updateById("B02", dup) == false, "update dup id rejected");
        expect(list.findById("B02") != nullptr, "update dup: original still exists");
    }

    // 10. selection sort: empty
    {
        std::vector<Candidate> v;
        selectionSortByScoreDesc(v);
        expect(v.empty(), "sort empty: remains empty");
    }

    // 11. selection sort: single element
    {
        std::vector<Candidate> v;
        Candidate a = makeCandidate("S1","Satu",5000,80,2,10,30,50);
        a.skorAkhir=70; a.skorM1=60; a.skorTerhitung=true;
        v.push_back(a);
        selectionSortByScoreDesc(v);
        expect(v.size()==1 && v[0].id=="S1", "sort single: unchanged");
    }

    // 12. selection sort: reverse order + whole-record swap
    {
        std::vector<Candidate> v;
        Candidate a = makeCandidate("A01","A",1000,10,1,1,1,1); a.skorAkhir=10; a.skorM1=10; a.skorM2=10; a.skorTerhitung=true;
        Candidate b = makeCandidate("B02","B",2000,20,2,2,2,2); b.skorAkhir=20; b.skorM1=20; b.skorM2=20; b.skorTerhitung=true;
        Candidate c = makeCandidate("C03","C",3000,30,3,3,3,3); c.skorAkhir=30; c.skorM1=30; c.skorM2=30; c.skorTerhitung=true;
        v.push_back(a); v.push_back(b); v.push_back(c); // reverse of desired
        selectionSortByScoreDesc(v);
        expect(v[0].id=="C03" && v[1].id=="B02" && v[2].id=="A01", "sort reverse: descending by skorAkhir");
        expect(v[0].nama=="C" && v[0].hasilPanenKgPerHa==3000, "sort reverse: whole record swapped");
    }

    // 13. tie-break: skorAkhir desc, then M1 desc, then ID asc
    {
        std::vector<Candidate> v;
        Candidate a = makeCandidate("B02","B",1000,10,1,1,1,1); a.skorAkhir=80; a.skorM1=70; a.skorM2=90; a.skorTerhitung=true;
        Candidate b = makeCandidate("A01","A",1000,10,1,1,1,1); b.skorAkhir=80; b.skorM1=70; b.skorM2=10; b.skorTerhitung=true;
        Candidate c = makeCandidate("C03","C",1000,10,1,1,1,1); c.skorAkhir=80; c.skorM1=90; c.skorM2=10; c.skorTerhitung=true;
        Candidate d = makeCandidate("D04","D",1000,10,1,1,1,1); d.skorAkhir=90; d.skorM1=10; d.skorM2=10; d.skorTerhitung=true;
        v.push_back(a); v.push_back(b); v.push_back(c); v.push_back(d);
        selectionSortByScoreDesc(v);
        expect(v[0].id=="D04", "tie-break: highest skorAkhir first");
        expect(v[1].id=="C03", "tie-break: same S then higher M1");
        expect(v[2].id=="A01" && v[3].id=="B02", "tie-break: same S,M1 then ID asc");
    }

    // 14. linear search by ID
    {
        LinkedList list;
        list.insertBack(makeCandidate("L001","Lahan Alfa",4000,70,2,8,20,40));
        list.insertBack(makeCandidate("L002","Lahan Bravo",5000,75,2,9,25,45));
        Node* found = linearSearchById(list, "L002");
        expect(found != nullptr && found->data.nama=="Lahan Bravo", "search id: found");
        Node* notFound = linearSearchById(list, "L999");
        expect(notFound == nullptr, "search id: not found");
        LinkedList empty;
        expect(linearSearchById(empty,"L001")==nullptr, "search id: empty list");
    }

    // 15. linear search by nama (domain attribute)
    {
        LinkedList list;
        list.insertBack(makeCandidate("L001","Lahan Alfa",4000,70,2,8,20,40));
        list.insertBack(makeCandidate("L002","Lahan Bravo",5000,75,2,9,25,45));
        Node* found = linearSearchByNama(list, "lahan bravo"); // case-insensitive
        expect(found != nullptr && found->data.id=="L002", "search nama: found case-insensitive");
        expect(linearSearchByNama(list, "Lahan Zulu")==nullptr, "search nama: not found");
    }

    // 16. scoring + ranking integration (min-max, VALID only, excludes invalid/incomplete)
    {
        LinkedList list;
        Candidate a = makeCandidate("A01","A",3000,60,1,5,15,30); // lower
        Candidate b = makeCandidate("B02","B",7000,90,4,12,40,70); // higher
        Candidate c = makeCandidate("C03","C",5000,75,2,8,25,50); // middle
        Candidate bad = makeCandidate("X99","Bad",-1,75,2,8,25,50); bad.status=RecordStatus::INVALID; bad.statusReason="hasil <= 0";
        Candidate inc = makeCandidate("Y99","Inc",5000,75,2,8,25,50); inc.status=RecordStatus::DATA_INCOMPLETE; inc.statusReason="field kosong";
        list.insertBack(a); list.insertBack(b); list.insertBack(c); list.insertBack(bad); list.insertBack(inc);
        std::vector<Candidate> ranking = buildRanking(list); // also calculates scores
        expect(ranking.size()==3, "ranking: only VALID included");
        expect(ranking[0].id=="B02", "ranking: best is B02");
        expect(ranking[2].id=="A01", "ranking: worst is A01");
        expect(ranking[0].skorAkhir > ranking[1].skorAkhir, "ranking: descending S");
        // excluded records not scored
        Node* nBad = list.findById("X99");
        Node* nInc = list.findById("Y99");
        expect(nBad!=nullptr && nBad->data.skorTerhitung==false, "ranking: INVALID not scored");
        expect(nInc!=nullptr && nInc->data.skorTerhitung==false, "ranking: DATA_INCOMPLETE not scored");
    }

    // 17. min-max edge case: max==min -> score 50
    {
        LinkedList list;
        Candidate a = makeCandidate("A01","A",5000,80,2,10,30,50);
        Candidate b = makeCandidate("B02","B",5000,80,2,10,30,50); // identical indicators
        list.insertBack(a); list.insertBack(b);
        std::vector<Candidate> ranking = buildRanking(list);
        expect(ranking.size()==2, "max==min: 2 records ranked");
        bool all50 = (std::abs(ranking[0].skorAkhir - 50.0) < 0.001) && (std::abs(ranking[1].skorAkhir - 50.0) < 0.001);
        expect(all50, "max==min: skorAkhir == 50 for all");
        // tie-break by ID asc when S and M1 same
        expect(ranking[0].id=="A01" && ranking[1].id=="B02", "max==min tie: ID asc");
    }

    // 18. M1 unit tests (indikator terpisah + agregasi)
    {
        // min, max, tengah (normalisasi BENEFIT)
        double sMin = M1::skorHasilPanenPerHa(2000, 2000, 8000);   // 0
        double sMax = M1::skorHasilPanenPerHa(8000, 2000, 8000);   // 100
        double sMid = M1::skorHasilPanenPerHa(5000, 2000, 8000);   // 50
        expect(std::abs(sMin - 0.0) < 0.001, "M1 hasil: min -> 0");
        expect(std::abs(sMax - 100.0) < 0.001, "M1 hasil: max -> 100");
        expect(std::abs(sMid - 50.0) < 0.001, "M1 hasil: tengah -> 50");

        double sKMin = M1::skorKualitasPanen(40, 40, 100);   // 0
        double sKMax = M1::skorKualitasPanen(100, 40, 100);  // 100
        double sKMid = M1::skorKualitasPanen(70, 40, 100);   // 50
        expect(std::abs(sKMin - 0.0) < 0.001, "M1 kualitas: min -> 0");
        expect(std::abs(sKMax - 100.0) < 0.001, "M1 kualitas: max -> 100");
        expect(std::abs(sKMid - 50.0) < 0.001, "M1 kualitas: tengah -> 50");

        double sFMin = M1::skorFrekuensiPanen(1, 1, 4); // 0
        double sFMax = M1::skorFrekuensiPanen(4, 1, 4); // 100
        double sFMid = M1::skorFrekuensiPanen(2, 1, 4); // 33.333...
        expect(std::abs(sFMin - 0.0) < 0.001, "M1 frekuensi: min -> 0");
        expect(std::abs(sFMax - 100.0) < 0.001, "M1 frekuensi: max -> 100");
        expect(std::abs(sFMid - (100.0/3.0)) < 0.001, "M1 frekuensi: tengah -> 33.33..");

        // max==min rule
        expect(std::abs(M1::skorBenefit(77, 77, 77) - 50.0) < 0.001, "M1 benefit: max==min -> 50");
        expect(std::abs(M1::skorCost(77, 77, 77) - 50.0) < 0.001, "M1 cost: max==min -> 50");
        expect(std::abs(M1::skorUrgency(77, 77, 77) - 50.0) < 0.001, "M1 urgency: max==min -> 50");

        // manual calculation example
        // hasil=5000 in [2000,8000] => 50; kualitas=70 in [40,100] => 50; frek=2 in [1,4] => 33.333..
        // M1 = 0.50*50 + 0.30*50 + 0.20*33.333.. = 25 + 15 + 6.666.. = 46.666..
        double m1Manual = M1::hitungM1(sMid, sKMid, sFMid);
        expect(std::abs(m1Manual - 46.6666667) < 0.01, "M1 agregasi: contoh manual 46.67");
        expect(std::abs(M1::TOTAL_BOBOT - 1.0) < 0.001, "M1 bobot total == 100%");

        // boundary categories / ordinal mapping (umum)
        auto u0 = M1::mapOrdinalUrgency(0); auto u4 = M1::mapOrdinalUrgency(4); auto uBad = M1::mapOrdinalUrgency(5);
        expect(u0.ok && std::abs(u0.score-0.0)<0.001, "urgency level 0 -> 0");
        expect(u4.ok && std::abs(u4.score-100.0)<0.001, "urgency level 4 -> 100");
        expect(!uBad.ok && uBad.status==RecordStatus::INVALID, "urgency unknown -> INVALID (bukan default)");
        auto c0 = M1::mapOrdinalCost(0); auto c4 = M1::mapOrdinalCost(4);
        expect(c0.ok && std::abs(c0.score-100.0)<0.001, "cost level 0 -> 100");
        expect(c4.ok && std::abs(c4.score-0.0)<0.001, "cost level 4 -> 0");

        // unknown/empty category
        auto catEmpty = M1::mapKategoriLabel("");
        auto catUnknown = M1::mapKategoriLabel("aneh");
        expect(!catEmpty.ok && catEmpty.status==RecordStatus::DATA_INCOMPLETE, "kategori kosong -> DATA_INCOMPLETE");
        expect(!catUnknown.ok && catUnknown.status==RecordStatus::INVALID, "kategori tak dikenal -> INVALID");
    }

    // 19. data kosong (DATA_INCOMPLETE) tidak dihitung M1/ranking
    {
        LinkedList list;
        Candidate inc = makeCandidate("I01","Kosong",5000,70,2,8,20,40);
        inc.status = RecordStatus::DATA_INCOMPLETE;
        inc.statusReason = "field wajib kosong";
        list.insertBack(inc);
        std::vector<Candidate> ranking = buildRanking(list);
        expect(ranking.empty(), "data kosong: tidak masuk ranking");
        Node* n = list.findById("I01");
        expect(n != nullptr && n->data.skorTerhitung == false, "data kosong: skor tidak dihitung");
    }

    // 20. M2 unit tests (indikator terpisah + turunan + agregasi)
    {
        // turunan dari variabel sumber yang tepat
        auto eAir = M2::hitungEfisiensiAir(10000.0, 800.0);      // kg/m3
        auto ePupuk = M2::hitungEfisiensiPupuk(10000.0, 250.0);  // kg/kg pupuk
        auto eTk = M2::hitungEfisiensiTenagaKerja(10000.0, 200.0); // kg/jam-orang
        expect(eAir.ok && std::abs(eAir.value - 12.5) < 0.001, "M2 turunan air: 10000/800=12.5");
        expect(ePupuk.ok && std::abs(ePupuk.value - 40.0) < 0.001, "M2 turunan pupuk: 10000/250=40");
        expect(eTk.ok && std::abs(eTk.value - 50.0) < 0.001, "M2 turunan TK: 10000/200=50");

        // pembagian nol / tidak sah
        auto badAir = M2::hitungEfisiensiAir(10000.0, 0.0);
        auto badPupuk = M2::hitungEfisiensiPupuk(10000.0, -1.0);
        auto badTk = M2::hitungEfisiensiTenagaKerja(0.0, 100.0);
        expect(!badAir.ok, "M2 pembagian nol air ditolak");
        expect(!badPupuk.ok, "M2 pembagi pupuk tidak sah ditolak");
        expect(!badTk.ok, "M2 total hasil tidak sah ditolak");

        // min, max, tengah (normalisasi BENEFIT)
        double sMin = M2::skorEfisiensiAir(5.0, 5.0, 15.0);    // 0
        double sMax = M2::skorEfisiensiAir(15.0, 5.0, 15.0);   // 100
        double sMid = M2::skorEfisiensiAir(10.0, 5.0, 15.0);   // 50
        expect(std::abs(sMin - 0.0) < 0.001, "M2 air: min -> 0");
        expect(std::abs(sMax - 100.0) < 0.001, "M2 air: max -> 100");
        expect(std::abs(sMid - 50.0) < 0.001, "M2 air: tengah -> 50");

        double sPMin = M2::skorEfisiensiPupuk(20.0, 20.0, 60.0);
        double sPMax = M2::skorEfisiensiPupuk(60.0, 20.0, 60.0);
        double sPMid = M2::skorEfisiensiPupuk(40.0, 20.0, 60.0);
        expect(std::abs(sPMin - 0.0) < 0.001 && std::abs(sPMax - 100.0) < 0.001 && std::abs(sPMid - 50.0) < 0.001, "M2 pupuk: min/max/tengah");

        double sTMin = M2::skorEfisiensiTenagaKerja(10.0, 10.0, 50.0);
        double sTMax = M2::skorEfisiensiTenagaKerja(50.0, 10.0, 50.0);
        double sTMid = M2::skorEfisiensiTenagaKerja(30.0, 10.0, 50.0);
        expect(std::abs(sTMin - 0.0) < 0.001 && std::abs(sTMax - 100.0) < 0.001 && std::abs(sTMid - 50.0) < 0.001, "M2 TK: min/max/tengah");

        // max==min
        expect(std::abs(M2::skorBenefit(9.0, 9.0, 9.0) - 50.0) < 0.001, "M2 benefit: max==min -> 50");
        expect(std::abs(M2::skorCost(9.0, 9.0, 9.0) - 50.0) < 0.001, "M2 cost: max==min -> 50");
        expect(std::abs(M2::skorUrgency(9.0, 9.0, 9.0) - 50.0) < 0.001, "M2 urgency: max==min -> 50");

        // contoh manual agregasi M2
        // air=10 in [5,15]=50, pupuk=40 in [20,60]=50, tk=30 in [10,50]=50 => M2 = 0.35*50 + 0.35*50 + 0.30*50 = 50
        double m2Manual = M2::hitungM2(sMid, sPMid, sTMid);
        expect(std::abs(m2Manual - 50.0) < 0.001, "M2 agregasi: contoh manual 50.0");
        expect(std::abs(M2::TOTAL_BOBOT - 1.0) < 0.001, "M2 bobot total == 100%");

        // nilai ekstrem sah (besar tapi positif/finite)
        auto extreme = M2::hitungEfisiensiAir(999999.0, 0.1);
        expect(extreme.ok && extreme.value > 0.0, "M2 nilai ekstrem sah diterima");
    }

    // 21. record INVALID (indikator tidak sah) tidak dihitung M2
    {
        LinkedList list;
        Candidate bad = makeCandidate("B01","Bad",5000,70,2,8,20,40);
        bad.status = RecordStatus::INVALID;
        bad.statusReason = "pupuk <= 0";
        list.insertBack(bad);
        std::vector<Candidate> ranking = buildRanking(list);
        expect(ranking.empty(), "M2 invalid: tidak masuk ranking");
        Node* n = list.findById("B01");
        expect(n != nullptr && n->data.skorTerhitung == false, "M2 invalid: skor tidak dihitung");
    }

    // 22. stack LIFO manual (riwayat undo)
    {
        UndoStack st;
        expect(st.isEmpty(), "stack: kosong di awal");
        expect(st.size() == 0, "stack: size 0 di awal");
        Action a1; a1.type = ActionType::ADD; a1.hasAfter = true; a1.after.id = "S01";
        Action a2; a2.type = ActionType::DELETE_REC; a2.hasBefore = true; a2.before.id = "S02";
        st.push(a1);
        st.push(a2);
        expect(st.size() == 2, "stack: size 2 setelah 2 push");
        Action pk;
        expect(st.peek(pk) && pk.type == ActionType::DELETE_REC && pk.before.id == "S02",
               "stack: peek mengembalikan top terakhir (LIFO)");
        Action out;
        expect(st.pop(out) && out.type == ActionType::DELETE_REC, "stack: pop pertama = aksi terakhir");
        expect(st.pop(out) && out.type == ActionType::ADD && out.after.id == "S01", "stack: pop kedua = aksi sebelumnya");
        expect(st.isEmpty(), "stack: kosong setelah semua pop");
        expect(!st.pop(out), "stack: pop pada stack kosong = false");
        expect(!st.peek(pk), "stack: peek pada stack kosong = false");
        st.push(a1); st.push(a2); st.clear();
        expect(st.isEmpty() && st.size() == 0, "stack: clear mengosongkan");
    }

    // 23. round-trip save/load 30 record
    {
        LinkedList original;
        LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", original);
        expect(lr.ok && original.count() == 30, "roundtrip: dataset awal termuat 30");
        const std::string rtPath = "/tmp/k05_roundtrip.csv";
        SaveResult sr = saveListToCsv(rtPath, original);
        expect(sr.ok, "roundtrip: save ok");
        expect(sr.writtenRows == 30, "roundtrip: 30 record tertulis");
        LinkedList reloaded;
        LoadResult lr2 = loadCsvToList(rtPath, reloaded);
        expect(lr2.ok, "roundtrip: load hasil save ok");
        expect(reloaded.count() == original.count(), "roundtrip: jumlah record sama");
        bool same = true;
        Node* a = original.head();
        Node* b = reloaded.head();
        while (a != nullptr && b != nullptr) {
            const Candidate& x = a->data;
            const Candidate& y = b->data;
            if (x.id != y.id || x.nama != y.nama || x.periode != y.periode ||
                x.areaHa != y.areaHa || x.hasilPanenKgPerHa != y.hasilPanenKgPerHa ||
                x.kualitas != y.kualitas || x.frekuensiPanen != y.frekuensiPanen ||
                x.totalHasilKg != y.totalHasilKg || x.volumeAirM3 != y.volumeAirM3 ||
                x.pupukKg != y.pupukKg || x.jamOrang != y.jamOrang ||
                x.efisiensiAir != y.efisiensiAir || x.efisiensiPupuk != y.efisiensiPupuk ||
                x.efisiensiTenagaKerja != y.efisiensiTenagaKerja || x.status != y.status) {
                same = false;
                break;
            }
            a = a->next;
            b = b->next;
        }
        if (a != nullptr || b != nullptr) same = false;
        expect(same, "roundtrip: seluruh field inti identik (presisi penuh)");
    }

    // 24. CSV escaping (koma, kutip, spasi tepi)
    {
        LinkedList list;
        Candidate c = makeCandidate("E01", "x", 5000, 70, 2, 10, 25, 50);
        c.nama = " Lahan, \"Emas\" Timur ";
        c.periode = "2026-P1,uji";
        list.insertBack(c);
        const std::string escPath = "/tmp/k05_escape.csv";
        SaveResult sr = saveListToCsv(escPath, list);
        expect(sr.ok, "escape: save ok");
        LinkedList reloaded;
        LoadResult lr = loadCsvToList(escPath, reloaded);
        expect(lr.ok, "escape: load ok");
        Node* n = reloaded.findById("E01");
        expect(n != nullptr && n->data.nama == c.nama, "escape: nama dengan koma/kutip/spasi utuh");
        expect(n != nullptr && n->data.periode == c.periode, "escape: periode dengan koma utuh");
    }

    // 25. error handling file (kosong/tidak ada/field kurang/duplikat/tulis)
    {
        const std::string emptyPath = "/tmp/k05_empty.csv";
        { std::ofstream out(emptyPath); }
        LinkedList list;
        LoadResult lr = loadCsvToList(emptyPath, list);
        expect(!lr.ok && !lr.errorMessage.empty(), "file kosong: load gagal dengan pesan");

        const std::string noFile = "/tmp/k05_tidak_ada.csv";
        LoadResult lr2 = loadCsvToList(noFile, list);
        expect(!lr2.ok && !lr2.errorMessage.empty(), "file tidak ditemukan: load gagal dengan pesan");

        const std::string shortPath = "/tmp/k05_short.csv";
        {
            std::ofstream out(shortPath);
            out << "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,efisiensi_air,efisiensi_pupuk,efisiensi_tenaga_kerja,status,data_origin,seed\n";
            out << "X1,Hanya Tiga,2026-P1\n";
        }
        LinkedList list2;
        LoadResult lr3 = loadCsvToList(shortPath, list2);
        expect(!lr3.ok && lr3.errorRow == 2, "field kurang: load gagal di baris 2");
        expect(list2.count() == 0, "field kurang: tidak ada partial insert");

        const std::string dupPath = "/tmp/k05_dup.csv";
        {
            std::ofstream out(dupPath);
            out << "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,efisiensi_air,efisiensi_pupuk,efisiensi_tenaga_kerja,status,data_origin,seed\n";
            const std::string row = "D1,Dup,2026-P1,1,5000,70,2,5000,500,200,100,10,25,50,VALID,SYNTHETIC,42\n";
            out << row << row;
        }
        LinkedList list3;
        LoadResult lr4 = loadCsvToList(dupPath, list3);
        expect(!lr4.ok && lr4.errorMessage.find("duplikat") != std::string::npos, "ID duplikat: load gagal");
        expect(list3.count() == 0, "ID duplikat: tidak ada partial insert");

        LinkedList preloaded;
        preloaded.insertBack(makeCandidate("KEEP", "Keep", 4000, 70, 2, 8, 20, 40));
        LoadResult lr5 = loadCsvToList(dupPath, preloaded);
        expect(!lr5.ok && preloaded.count() == 1 && preloaded.findById("KEEP") != nullptr,
               "load gagal: data aktif lama tidak berubah (transaksional)");

        SaveResult sr = saveListToCsv("/tmp", preloaded);
        expect(!sr.ok && !sr.errorMessage.empty(), "error tulis: gagal simpan ke direktori");
    }

    std::cout << "=== SELFTEST SUMMARY ===\n";
    std::cout << "PASSED: " << passed << "\n";
    std::cout << "FAILED: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}

static void printUsage() {
    std::cout << "K05 - Pengelolaan Produktivitas Pertanian (tahap 09)\n";
    std::cout << "Usage:\n";
    std::cout << "  ./app --menu              Jalankan menu console interaktif\n";
    std::cout << "  ./app --load <csv_path>   Load CSV and display summary\n";
    std::cout << "  ./app --selftest          Run built-in tests\n";
    std::cout << "  ./app --search-id <csv_path> <id>\n";
    std::cout << "  ./app --search-nama <csv_path> <nama>\n";
    std::cout << "  ./app --ranking <csv_path> Show ranking (VALID only)\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printUsage();
        return 1;
    }
    std::string cmd = argv[1];
    if (cmd == "--selftest") {
        return runSelfTest();
    }
    if (cmd == "--menu") {
        AppContext ctx;
        // default: coba muat dataset bila ada
        LoadResult lr = loadCsvToList(ctx.dataPath, ctx.list);
        if (lr.ok) {
            ctx.hasData = true;
            std::cout << "Dataset dimuat: " << lr.loadedRows << " record (default " << ctx.dataPath << ")\n";
        } else {
            std::cout << "Dataset default belum dimuat: " << lr.errorMessage << "\n";
            ctx.list.clear();
        }
        mainMenu(ctx);
        return 0;
    }
    if (cmd == "--load") {
        if (argc < 3) {
            std::cerr << "Error: --load membutuhkan path CSV\n";
            return 1;
        }
        std::string path = argv[2];
        LinkedList list;
        LoadResult lr = loadCsvToList(path, list);
        if (!lr.ok) {
            std::cerr << "LOAD FAILED";
            if (lr.errorRow > 0) std::cerr << " at line " << lr.errorRow;
            std::cerr << ": " << lr.errorMessage << "\n";
            return 1;
        }
        std::cout << "LOAD OK: " << lr.loadedRows << " record dimuat (dari " << lr.totalRows << " baris data)\n";
        std::cout << "Count list: " << list.count() << "\n";
        std::cout << "--- 5 record pertama (preview) ---\n";
        Node* cur = list.head();
        int shown = 0;
        std::cout << "ID,Nama,Status\n";
        while (cur != nullptr && shown < 5) {
            std::cout << cur->data.id << "," << cur->data.nama << "," << statusToString(cur->data.status) << "\n";
            cur = cur->next;
            ++shown;
        }
        std::cout << "--- akhir preview ---\n";
        return 0;
    }
    if (cmd == "--search-id") {
        if (argc < 4) { std::cerr << "Error: --search-id membutuhkan <csv_path> <id>\n"; return 1; }
        LinkedList list; LoadResult lr = loadCsvToList(argv[2], list);
        if (!lr.ok) { std::cerr << "LOAD FAILED: " << lr.errorMessage << "\n"; return 1; }
        Node* found = linearSearchById(list, argv[3]);
        if (found == nullptr) { std::cout << "NOT FOUND: " << argv[3] << "\n"; return 2; }
        std::cout << "FOUND: " << found->data.id << " | " << found->data.nama << " | " << statusToString(found->data.status) << "\n";
        return 0;
    }
    if (cmd == "--search-nama") {
        if (argc < 4) { std::cerr << "Error: --search-nama membutuhkan <csv_path> <nama>\n"; return 1; }
        LinkedList list; LoadResult lr = loadCsvToList(argv[2], list);
        if (!lr.ok) { std::cerr << "LOAD FAILED: " << lr.errorMessage << "\n"; return 1; }
        Node* found = linearSearchByNama(list, argv[3]);
        if (found == nullptr) { std::cout << "NOT FOUND: " << argv[3] << "\n"; return 2; }
        std::cout << "FOUND: " << found->data.id << " | " << found->data.nama << " | " << statusToString(found->data.status) << "\n";
        return 0;
    }
    if (cmd == "--ranking") {
        if (argc < 3) { std::cerr << "Error: --ranking membutuhkan <csv_path>\n"; return 1; }
        LinkedList list; LoadResult lr = loadCsvToList(argv[2], list);
        if (!lr.ok) { std::cerr << "LOAD FAILED: " << lr.errorMessage << "\n"; return 1; }
        std::cout << "=== CALL STACK (konseptual) ===\n";
        std::cout << "main() -> showRanking() -> buildRanking() -> calculateScores() -> skorBenefit()\n";
        std::cout << "===============================\n";
        showRanking(list);
        return 0;
    }

    printUsage();
    return 1;
}
