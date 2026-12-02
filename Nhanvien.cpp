#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

class NhanVien {
protected:
    string ten;
    string ma;
    double hsl;
    double phuCap;

public:
    NhanVien() : ten(""), ma(""), hsl(0), phuCap(0) {}
    NhanVien(string ten, string ma, double hsl, double phuCap)
        : ten(ten), ma(ma), hsl(hsl), phuCap(phuCap) {}
    virtual ~NhanVien() {}

    virtual void nhap() {
        cout << "Nhap ma: ";
        getline(cin >> ws, ma);
        cout << "Nhap ho ten: ";
        getline(cin, ten);
        cout << "Nhap he so luong (HSL): ";
        cin >> hsl;
        cout << "Nhap phu cap: ";
        cin >> phuCap;
    }

    virtual double tinhLuong() const {
        return hsl * 2340 + phuCap;
    }

    virtual void in() const {
        cout << fixed << setprecision(0);
        cout << "Ma: " << ma
             << " | Ten: " << ten
             << " | HSL: " << setprecision(2) << hsl
             << " | Phu cap: " << setprecision(0) << phuCap
             << " | Luong: " << tinhLuong() << "\n";
    }
};

class CanBo : public NhanVien {
private:
    string chucVu;
    double phuCapChucVu;

public:
    CanBo() : NhanVien(), chucVu(""), phuCapChucVu(0) {}
    CanBo(string ten, string ma, double hsl, double phuCap, string chucVu, double phuCapChucVu)
        : NhanVien(ten, ma, hsl, phuCap), chucVu(chucVu), phuCapChucVu(phuCapChucVu) {}

    void nhap() {
        NhanVien::nhap();
        cout << "Nhap chuc vu (Giam doc, Truong phong, ...): ";
        getline(cin >> ws, chucVu);
        cout << "Nhap phu cap chuc vu: ";
        cin >> phuCapChucVu;
    }

    double tinhLuong() const {
        return NhanVien::tinhLuong() + phuCapChucVu;
    }

    void in() const {
        cout << fixed << setprecision(0);
        cout << "Ma: " << ma
             << " | Ten: " << ten
             << " | Chuc vu: " << chucVu
             << " | HSL: " << setprecision(2) << hsl
             << " | Phu cap: " << setprecision(0) << phuCap
             << " | PC chuc vu: " << phuCapChucVu
             << " | Luong: " << tinhLuong() << "\n";
    }
};

int main() {
    int n;
    cout << "Nhap so luong nhan su: ";
    cin >> n;

    NhanVien* ds[100];

    for (int i = 0; i < n; ++i) {
        int loai;
        cout << "\nNhap thong tin nguoi thu " << i + 1 << " (1: Nhan vien, 2: Can bo): ";
        cin >> loai;

        if (loai == 1) {
            ds[i] = new NhanVien();
        } else {
            ds[i] = new CanBo();
        }
        ds[i]->nhap();
    }

    cout << "\n--- DANH SACH NHAN SU VA LUONG ---\n";
    for (int i = 0; i < n; ++i) {
        ds[i]->in();
    }

    for (int i = 0; i < n; ++i) {
        delete ds[i];
    }

    return 0;
}
