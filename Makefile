CC = gcc

UVSQLIBS = uvsqgraphic

CFLAGS = -O2 -Wall $(shell sdl2-config --cflags) -I$(UVSQLIBS)
LDLIBS = $(shell sdl2-config --libs) -lSDL2_ttf -lm

#objets pour morphing
OBJ_MORPHING = morphing.o afficher.o lire_ecrire.o points.o selection_points.o triangulation.o uvsqgraphic/uvsqgraphics_2.o

#objets pour convertir_dossier
OBJ_CONVERTIR = convertir.o convertir_dossier.o

all: morphing convertir_dossier

run: morphing
	./morphing

morphing: $(OBJ_MORPHING)
	$(CC) $(OBJ_MORPHING) $(LDLIBS) -o morphing

convertir_dossier : $(OBJ_CONVERTIR)
	$(CC) $(OBJ_CONVERTIR) $(LDLIBS) -o convertir_dossier

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

video:
	ffmpeg -y -framerate 10 -i images_ppm/etape_%02d.ppm \
	-vf "pad=ceil(iw/2)*2:ceil(ih/2)*2" \
	-c:v libx264 -pix_fmt yuv420p morphing.mp4
clean_ppm:
	rm -rf images_ppm/*.ppm

clean:
	rm -f *.o morphing  convertir_dossier
