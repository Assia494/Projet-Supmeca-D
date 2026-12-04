crashTech : main.o initialisation.o utiles.o files.o year_data.o age_data.o crash_data.o place_du_mort.o
	gcc main.o initialisation.o utiles.o files.o year_data.o age_data.o crash_data.o place_du_mort.o -o crashTech

main.o : main.c main.h structures.h initialisation.h utiles.h files.h year_data.h age_data.h crash_data.h place_du_mort.h
	gcc -c main.c

initialisation.o : initialisation.c initialisation.h structures.h
	gcc -c initialisation.c

utiles.o : utiles.c utiles.h structures.h
	gcc -c utiles.c

files.o : files.c files.h structures.h initialisation.h
	gcc -c files.c

year_data.o : year_data.c year_data.h structures.h initialisation.h files.h utiles.h
	gcc -c year_data.c

age_data.o : age_data.c age_data.h structures.h initialisation.h files.h utiles.h
	gcc -c age_data.c

crash_data.o : crash_data.c crash_data.h structures.h initialisation.h files.h utiles.h
	gcc -c crash_data.c

place_du_mort.o : place_du_mort.c place_du_mort.h structures.h initialisation.h files.h utiles.h
	gcc -c place_du_mort.c

clean :
	rm -f *.o crashTech
