//  Viết chương trình nhập vào 2 phân số (gồm 2 số nguyên là tử số và mẫu số). 
//  Sau đó cộng, trừ, nhân, chia hai Phân Số đó và rút gọn phân số nếu có thể.

#include <stdio.h>

int ucln(int a, int b) {
    if (b == 0) return a;
    return ucln(b, a % b);
}

void rutgon(int *tu, int *mau) {
    int u = ucln(*tu, *mau);
    *tu /= u;
    *mau /= u;
    if (*mau < 0) {  
        *mau = -*mau;
        *tu = -*tu;
    }
}

int main() {
    int tu1, mau1, tu2, mau2;

    printf("Nhap tu so va mau so cua phan so thu nhat: ");
    scanf("%d %d", &tu1, &mau1);

    printf("Nhap tu so va mau so cua phan so thu hai: ");
    scanf("%d %d", &tu2, &mau2);

    int t_cong = tu1 * mau2 + tu2 * mau1;
    int m_cong = mau1 * mau2;
    rutgon(&t_cong, &m_cong);

    int t_tru = tu1 * mau2 - tu2 * mau1;
    int m_tru = mau1 * mau2;
    rutgon(&t_tru, &m_tru);

    int t_nhan = tu1 * tu2;
    int m_nhan = mau1 * mau2;
    rutgon(&t_nhan, &m_nhan);

    int t_chia = tu1 * mau2;
    int m_chia = mau1 * tu2;
    rutgon(&t_chia, &m_chia);

    printf("\nKet qua:\n");
    printf("Cong: %d/%d\n", t_cong, m_cong);
    printf("Tru: %d/%d\n", t_tru, m_tru);
    printf("Nhan: %d/%d\n", t_nhan, m_nhan);
    printf("Chia: %d/%d\n", t_chia, m_chia);

    return 0;
}
