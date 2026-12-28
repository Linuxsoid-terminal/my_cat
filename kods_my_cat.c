#include <stdio.h>
// Для printf (вывод ошибок)
#include <fcntl.h>
// Для open()
#include <unistd.h>
// Для read(), write(), close()
#include <errno.h>
// Для errno и perror()
#include <string.h>


int main (int argc, char *argv[]) {
    int flag_status = 0;
    // flag_status это вспомагательная переменная для флага -n 0 - флаг отключён а 1 флаг включён, по умолчанию я поставил значение ноль (флаг отключён), но в дольнейшем при выполнении определённого условия значение flag_status изменится на 1 т.е номерация строк (-n) включёна.
    if (argc == 1) {
        printf("Вы не ввели название файла которое хотите запускить.\nПожалуйсто перезапутите программу :)");
        return 1;
    }
    if (argc == 3){
        if (strcmp(argv[2], "-n") == 0){
            flag_status = 1;
            printf("Номерация строк включена :)\n");}
        else {
                printf("Программа не поддерживает флаг:\n %s", argv[2]);
                return 1 ;
            }
    }
    char keis[1024];
    // Размер массива 1024 байта или же 1 килобайт означает что в массив будет передоваться по 1024.
    ssize_t ch_zapis_simvol_v_massive ;
    ssize_t ch_simvol_v_file = 0;
    // ssize_t это особый спецальный числовой тип данных для системных вызовов read и write. На arch по умолчанию размер которое занимает число с этим типом данных 8 байт так же как и long. Диопазон значений от -1 до 9223372036854775807. -1 это ошибка.А >=0 1 это уже реальное число
    long long nomer_stroky = 1;
    int perm_adres = open(argv[1], O_RDONLY);
    if (perm_adres == -1 ){
        perror("Такого файла нет.\nПожалуйсто перезапутите программу :)\n");
        return 1;}
        if (flag_status == 1) {
            printf("%lld)", nomer_stroky);
            fflush(stdout);
            // приказываем проге незамедлительно выводит nomer_stroky.Если мы это не сделаем то printf сработает только после write хотя если смотреть на код такого не должно быть.Но вот такие приколы у системного рограммирования :)
        }
    while ((ch_zapis_simvol_v_massive = read(perm_adres, keis, 1024)) > 0) {
        if (flag_status == 1) {
            int index = 0;
            // index это посути номер сивола.
            // И да если что напоминаю машина(компютер) щетает символы от 0 а не от 1.Например в слове 'Tere' нулевой символ это 'T' а первый символ 'e' и тагдалее.
            while (index < ch_zapis_simvol_v_massive) {
                write(1,&keis[index],1);
                // Выводим на консоль содержимое массива keis по одному символу.
                if (keis[index] == '\n') {
                    nomer_stroky ++;
                    printf("%lld)", nomer_stroky);
                    fflush(stdout);
                    // приказываем проге незамедлительно выводит nomer_stroky.Если мы это не сделаем то printf сработает только после write хотя если смотреть на код такого не должно быть.Но вот такие приколы у системного рограммирования :)
                }
                index ++;
            }
        }
        if (flag_status == 0){
            write(1,keis , ch_zapis_simvol_v_massive);
            // мы как бы говорим ядру: выведи на херню под номерком 1 массив с именем keis
            // количество символов которое указано в переменной ch_zapis_simvol_v_massive.
        }

        ch_simvol_v_file = ch_simvol_v_file + ch_zapis_simvol_v_massive;
    }
    close(perm_adres);
    printf("Было выведено:\n    %zd \n", ch_simvol_v_file);

}
