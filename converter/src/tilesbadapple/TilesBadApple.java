package tilesbadapple;

import java.awt.Color;
import java.io.File;
import javax.imageio.ImageIO;
import java.awt.image.BufferedImage;
import java.io.BufferedOutputStream;
import java.io.FileOutputStream;
import java.io.IOException;
import java.util.Arrays;

public class TilesBadApple {

    public static void main(String[] args) {
        File vid = new File("frames");
        File[] frames = vid.listFiles();
        Arrays.sort(frames);
        
        
        try (BufferedOutputStream salida = new BufferedOutputStream(new FileOutputStream("bad_apple.bin"))) {
            for (int cont = 0; cont < frames.length; cont++) {
            BufferedImage imagen = ImageIO.read(frames[cont]);

            for (int y = 0; y <= 159; y++) {
                for (int x = 0; x <= 239; x+=8) {
                    int acum = 0;
                    for (int i = 0; i < 8; i++) {
                        
                        
                        int rgb = imagen.getRGB((x + i), y);
                        Color color = new Color(rgb);
                        if (color.getRed() > 127) {
                            acum|=1<<i;
                        }
                        
                    }
                    salida.write(acum);
                }

            }
            }
        } catch (IOException e) {
            System.err.println("Error " + e);
        }
    }

}
