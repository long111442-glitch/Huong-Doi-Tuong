#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

string chuyenSoSangChuoi(int so) {
    stringstream ss;
    ss << so;
    return ss.str();
}

class HoaDon;

class Nguoi {
protected:
    string hoTen;
    string soDienThoai;

public:
    Nguoi() : hoTen(""), soDienThoai("") {}
    Nguoi(string ten, string sdt) : hoTen(ten), soDienThoai(sdt) {}
    virtual ~Nguoi() {}

    string getHoTen() const { return hoTen; }

    virtual void nhap() {
        cout << "Nhap ho ten: ";
        getline(cin >> ws, hoTen);
        cout << "Nhap so dien thoai: ";
        getline(cin, soDienThoai);
    }

    virtual void xuat() const {
        cout << hoTen << " (SDT: " << soDienThoai << ")";
    }

    virtual string hienThiThongTin() const {
        return hoTen + " (SDT: " + soDienThoai + ")";
    }
};

class KhachHang : public Nguoi {
private:
    string maKH;
    int diemTichLuy;

public:
    KhachHang() : Nguoi(), maKH(""), diemTichLuy(0) {}
    KhachHang(string ma, string ten, string sdt, int diem = 0)
        : Nguoi(ten, sdt), maKH(ma), diemTichLuy(diem) {}

    int getDiemTichLuy() const { return diemTichLuy; }

    int congDiem(double soTienMua) {
        int diemMoi = static_cast<int>(soTienMua / 10000);
        diemTichLuy += diemMoi;
        return diemMoi;
    }

    void nhap() {
        cout << "Nhap ma khach hang (VD: KH01): ";
        getline(cin >> ws, maKH);
        Nguoi::nhap();
        cout << "Nhap diem tich luy hien co: ";
        cin >> diemTichLuy;
    }

    void xuat() const {
        cout << "[" << maKH << "] ";
        Nguoi::xuat();
        cout << " - Diem tich luy: " << diemTichLuy << "\n";
    }

    string hienThiThongTin() const {
        return "[" + maKH + "] " + Nguoi::hienThiThongTin() + " - Diem tich luy: " + chuyenSoSangChuoi(diemTichLuy);
    }
};

class ChuCuaHang : public Nguoi {
private:
    string tenCuaHang;

public:
    ChuCuaHang() : Nguoi(), tenCuaHang("") {}
    ChuCuaHang(string ten, string sdt, string tenCH)
        : Nguoi(ten, sdt), tenCuaHang(tenCH) {}

    string getTenCuaHang() const { return tenCuaHang; }

    void nhap() {
        Nguoi::nhap();
        cout << "Nhap ten cua hang: ";
        getline(cin >> ws, tenCuaHang);
    }

    void xuat() const {
        Nguoi::xuat();
        cout << " - Cua hang: " << tenCuaHang << "\n";
    }

    string hienThiThongTin() const {
        return Nguoi::hienThiThongTin() + " - Cua hang: " + tenCuaHang;
    }

    bool duyetVaChietKhau(HoaDon& hd, double phanTramGiam);
};

class SanPham {
private:
    string tenSP;
    double donGia;
    int soLuong;

public:
    SanPham(string ten, double gia, int sl)
        : tenSP(ten), donGia(gia), soLuong(sl) {}

    string getTenSP() const { return tenSP; }
    double getDonGia() const { return donGia; }
    int getSoLuong() const { return soLuong; }

    double tinhThanhTien() const {
        return donGia * soLuong;
    }
};

class HoaDon {
private:
    string maHD;
    string ngayTao;
    KhachHang* khachHang;
    ChuCuaHang* chuCuaHang;
    vector<SanPham> danhSachSP;
    double phanTramGiam;
    string trangThai;

public:
    HoaDon(string ma, string ngay, KhachHang& kh, ChuCuaHang& chu)
        : maHD(ma), ngayTao(ngay), khachHang(&kh), chuCuaHang(&chu),
          phanTramGiam(0), trangThai("Cho duyet") {}

    string getMaHD() const { return maHD; }
    string getNgayTao() const { return ngayTao; }
    string getTrangThai() const { return trangThai; }
    double getPhanTramGiam() const { return phanTramGiam; }
    KhachHang& getKhachHang() { return *khachHang; }
    ChuCuaHang& getChuCuaHang() { return *chuCuaHang; }
    const vector<SanPham>& getDanhSachSP() const { return danhSachSP; }

    void setTrangThai(string tt) { trangThai = tt; }

    void themSanPham(string tenSP, double donGia, int soLuong) {
        danhSachSP.push_back(SanPham(tenSP, donGia, soLuong));
    }

    double tinhTongTienGoc() const {
        double tong = 0;
        for (size_t i = 0; i < danhSachSP.size(); ++i) {
            tong += danhSachSP[i].tinhThanhTien();
        }
        return tong;
    }

    void apDungGiamGia(double phanTram) {
        phanTramGiam = phanTram;
    }

    double tinhTongThanhToan() const {
        double tongGoc = tinhTongTienGoc();
        double tienGiam = tongGoc * (phanTramGiam / 100.0);
        return tongGoc - tienGiam;
    }
};

bool ChuCuaHang::duyetVaChietKhau(HoaDon& hd, double phanTramGiam) {
    if (phanTramGiam >= 0 && phanTramGiam <= 50) {
        hd.apDungGiamGia(phanTramGiam);
        hd.setTrangThai("Da duyet boi " + hoTen);
        return true;
    } else {
        cout << "Loi: Muc chiet khau vuot qua quyen han (toi da 50%).\n";
        return false;
    }
}

void xuLyThanhToanVaInHoaDon(HoaDon& hd, double mucGiamGia = 0) {
    hd.getChuCuaHang().duyetVaChietKhau(hd, mucGiamGia);
    double tongPhaiTra = hd.tinhTongThanhToan();
    int diemCong = hd.getKhachHang().congDiem(tongPhaiTra);

    cout << "\n" << string(65, '=') << "\n";
    cout << "CUA HANG: " << hd.getChuCuaHang().getTenCuaHang() << "\n";
    cout << "Chu cua hang: " << hd.getChuCuaHang().hienThiThongTin() << "\n";
    cout << string(65, '-') << "\n";
    cout << "HOA DON BAN HANG: #" << hd.getMaHD() << "\n";
    cout << "Ngay lap:   " << hd.getNgayTao() << "\n";
    cout << "Trang thai: " << hd.getTrangThai() << "\n";
    cout << "Khach hang: " << hd.getKhachHang().hienThiThongTin() << "\n";
    cout << string(65, '-') << "\n";

    cout << left << setw(25) << "Ten san pham"
         << right << setw(8) << "SL"
         << setw(15) << "Don gia"
         << setw(17) << "Thanh tien" << "\n";

    cout << fixed << setprecision(0);
    const vector<SanPham>& ds = hd.getDanhSachSP();
    for (size_t i = 0; i < ds.size(); ++i) {
        cout << left << setw(25) << ds[i].getTenSP()
             << right << setw(8) << ds[i].getSoLuong()
             << setw(15) << ds[i].getDonGia()
             << setw(17) << ds[i].tinhThanhTien() << "\n";
    }

    cout << string(65, '-') << "\n";
    double tongGoc = hd.tinhTongTienGoc();
    cout << left << setw(40) << "Tong tien hang:" << right << setw(22) << tongGoc << " VND\n";
    cout << left << setw(40) << ("Chiet khau (" + chuyenSoSangChuoi((int)hd.getPhanTramGiam()) + "%):")
         << right << setw(22) << -(tongGoc - tongPhaiTra) << " VND\n";
    cout << left << setw(40) << "TONG THANH TOAN:" << right << setw(22) << tongPhaiTra << " VND\n";
    cout << "-> Khach hang duoc cong them " << diemCong
         << " diem (Tong diem moi: " << hd.getKhachHang().getDiemTichLuy() << ")\n";
    cout << string(65, '=') << "\n\n";
}

void luuLichSuGiaoDich(vector<HoaDon>& danhSachHD, const HoaDon& hd) {
    danhSachHD.push_back(hd);
    cout << "[He thong] Da luu hoa don #" << hd.getMaHD() << " vao co so du lieu.\n";
}

int main() {
    vector<HoaDon> heThongHoaDon;

    cout << "--- NHAP THONG TIN CHU CUA HANG ---\n";
    ChuCuaHang chuShop;
    chuShop.nhap();

    cout << "\n--- NHAP THONG TIN KHACH HANG ---\n";
    KhachHang khach1;
    khach1.nhap();

    HoaDon hd1("HD2026-01", "02/12/2026 14:38", khach1, chuShop);

    int soMatHang;
    cout << "\nNhap so luong mat hang khach mua: ";
    cin >> soMatHang;

    for (int i = 0; i < soMatHang; ++i) {
        string tenSP;
        double gia;
        int sl;
        cout << "San pham thu " << i + 1 << ":\n";
        cout << "  - Ten san pham: ";
        getline(cin >> ws, tenSP);
        cout << "  - Don gia: ";
        cin >> gia;
        cout << "  - So luong: ";
        cin >> sl;

        hd1.themSanPham(tenSP, gia, sl);
    }

    double phanTramGiam;
    cout << "\nNhap % chiet khau chu cua hang ap dung (0 - 50): ";
    cin >> phanTramGiam;

    xuLyThanhToanVaInHoaDon(hd1, phanTramGiam);
    luuLichSuGiaoDich(heThongHoaDon, hd1);

    int n;
    cout << "\nNhap so luong doi tuong trong mang a: ";
    cin >> n;

    Nguoi* a[100];
    for (int i = 0; i < n; ++i) {
        int loai;
        cout << "\nNhap phan tu a[" << i << "] (1: KhachHang, 2: ChuCuaHang): ";
        cin >> loai;
        if (loai == 1) {
            a[i] = new KhachHang();
        } else {
            a[i] = new ChuCuaHang();
        }
        a[i]->nhap();
    }

    cout << "\n--- DANH SACH MANG A ---\n";
    for (int i = 0; i < n; ++i) {
        cout << "a[" << i << "]: ";
        a[i]->xuat();
    }

    for (int i = 0; i < n; ++i) {
        delete a[i];
    }

    return 0;
}
