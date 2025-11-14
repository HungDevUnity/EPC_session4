#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int msv;
    char ten[50];
    char gioiTinh[10];
    float toan, ly, hoa;
    float gpa;
} SinhVien;

float tinhGPA(SinhVien sv) {
    return (sv.toan + sv.ly + sv.hoa) / 3.0;
}

void nhap1SV(SinhVien *sv) {
    printf("Nhap ma sinh vien: ");
    scanf("%d", &sv->msv);

    printf("Nhap ten: ");
    fflush(stdin);
    gets(sv->ten);

    printf("Nhap gioi tinh (Nam/Nu): ");
    fflush(stdin);
    gets(sv->gioiTinh);

    printf("Nhap diem Toan, Ly, Hoa: ");
    scanf("%f %f %f", &sv->toan, &sv->ly, &sv->hoa);

    sv->gpa = tinhGPA(*sv);
}

void xuat1SV(SinhVien sv) {
    printf("%5d | %-20s | %-5s | %4.1f %4.1f %4.1f | GPA: %.2f\n",
           sv.msv, sv.ten, sv.gioiTinh, sv.toan, sv.ly, sv.hoa, sv.gpa);
}

void nhapDS(SinhVien ds[], int *n) {
    printf("Nhap so sinh vien: ");
    scanf("%d", n);

    for (int i = 0; i < *n; i++) {
        printf("\nNhap sinh vien thu %d:\n", i + 1);
        nhap1SV(&ds[i]);
    }
}

void xuatDS(SinhVien ds[], int n) {
    printf("\n=== DANH SACH SINH VIEN ===\n");
    for (int i = 0; i < n; i++) {
        xuat1SV(ds[i]);
    }
}

void svMaxGPA(SinhVien ds[], int n) {
    float max = ds[0].gpa;
    for (int i = 1; i < n; i++)
        if (ds[i].gpa > max)
            max = ds[i].gpa;

    printf("\nSinh vien co GPA cao nhat:\n");
    for (int i = 0; i < n; i++)
        if (ds[i].gpa == max)
            xuat1SV(ds[i]);
}

void svMinGPA(SinhVien ds[], int n) {
    float min = ds[0].gpa;
    for (int i = 1; i < n; i++)
        if (ds[i].gpa < min)
            min = ds[i].gpa;

    printf("\nSinh vien co GPA thap nhat:\n");
    for (int i = 0; i < n; i++)
        if (ds[i].gpa == min)
            xuat1SV(ds[i]);
}

void timMSV(SinhVien ds[], int n, int msv) {
    for (int i = 0; i < n; i++)
        if (ds[i].msv == msv) {
            printf("\nDa tim thay sinh vien:\n");
            xuat1SV(ds[i]);
            return;
        }
    printf("\nKhong tim thay sinh vien!\n");
}

void timTen(SinhVien ds[], int n, char tenTim[]) {
    printf("\nTat ca sinh vien co ten %s:\n", tenTim);
    int found = 0;
    for (int i = 0; i < n; i++)
        if (strcmp(ds[i].ten, tenTim) == 0) {
            xuat1SV(ds[i]);
            found = 1;
        }
    if (!found) printf("Khong co sinh vien nao!\n");
}

void sapXep(SinhVien ds[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (ds[i].gpa < ds[j].gpa) {
                SinhVien tmp = ds[i];
                ds[i] = ds[j];
                ds[j] = tmp;
            }
    printf("\nDa sap xep xong!\n");
}

void capNhat(SinhVien ds[], int n, int msv) {
    for (int i = 0; i < n; i++)
        if (ds[i].msv == msv) {
            printf("\nNhap thong tin moi:\n");
            nhap1SV(&ds[i]);
            return;
        }
    printf("Khong tim thay sinh vien!\n");
}

void xoaMSV(SinhVien ds[], int *n, int msv) {
    for (int i = 0; i < *n; i++)
        if (ds[i].msv == msv) {
            for (int j = i; j < *n - 1; j++)
                ds[j] = ds[j + 1];
            (*n)--;
            printf("Da xoa!\n");
            return;
        }
    printf("Khong tim thay sinh vien!\n");
}

void themSV(SinhVien ds[], int *n, int vt) {
    if (vt < 0 || vt > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }

    for (int i = *n; i > vt; i--)
        ds[i] = ds[i - 1];

    printf("\nNhap sinh vien moi:\n");
    nhap1SV(&ds[vt]);

    (*n)++;
}

void xoaGioiTinhNam(SinhVien ds[], int *n) {
    int i = 0;
    while (i < *n) {
        if (strcmp(ds[i].gioiTinh, "Nam") == 0) {
            for (int j = i; j < *n - 1; j++)
                ds[j] = ds[j + 1];
            (*n)--;
        } else i++;
    }
    printf("Da xoa tat ca sinh vien gioi tinh Nam!\n");
}


int main() {
    SinhVien ds[MAX];
    int n = 0, chon;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap & xuat danh sach\n");
        printf("2. Sinh vien co GPA cao nhat\n");
        printf("3. Sinh vien co GPA thap nhat\n");
        printf("4. Tim sinh vien ma = 123\n");
        printf("5. Tim sinh vien ten Nam\n");
        printf("6. Sap xep giam dan theo GPA\n");
        printf("7. Cap nhat sinh vien ma = 123\n");
        printf("8. Xoa sinh vien ma = 123\n");
        printf("9. Them sinh vien o vi tri i\n");
        printf("10. Xoa tat ca sinh vien gioi tinh Nam\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &chon);

        int vt;

        switch(chon) {
            case 1:
                nhapDS(ds, &n);
                xuatDS(ds, n);
                break;
            case 2:
                svMaxGPA(ds, n);
                break;
            case 3:
                svMinGPA(ds, n);
                break;
            case 4:
                timMSV(ds, n, 123);
                break;
            case 5:
                timTen(ds, n, "Nam");
                break;
            case 6:
                sapXep(ds, n);
                xuatDS(ds, n);
                break;
            case 7:
                capNhat(ds, n, 123);
                break;
            case 8:
                xoaMSV(ds, &n, 123);
                break;
            case 9:
                printf("Nhap vi tri muon them: ");
                scanf("%d", &vt);
                themSV(ds, &n, vt);
                break;
            case 10:
                xoaGioiTinhNam(ds, &n);
                break;
        }
    } while (chon != 0);

    return 0;
}
