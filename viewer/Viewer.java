// Fun fact: I made this template script way back in 2022, and I literally drag and drop it everywhere now. It was a better time.

import java.awt.Color;
import java.awt.Dimension;
import java.awt.Font;
import java.awt.Graphics;
import java.awt.Graphics2D;
import java.awt.GraphicsEnvironment;
import java.awt.RenderingHints;

import java.awt.event.MouseEvent;
import java.awt.event.MouseListener;
import java.awt.event.MouseMotionListener;
import java.awt.event.KeyEvent;
import java.awt.event.KeyListener;

import java.util.Scanner;
import java.io.File;

import javax.swing.JFrame;
import javax.swing.JPanel;
import javax.swing.SwingUtilities;

public class Viewer extends JPanel implements MouseListener, MouseMotionListener, KeyListener {

    public static final int PREF_W = 800;
    public static final int PREF_H = 600;

    Font font;

    static class Node {
        int val, x, y;
        boolean red;
        Node left, right;
    }

    static Node root;
    static String s;
    static int pos, counter;
    
    public Viewer() {
        this.setFocusable(true);
        this.setBackground(Color.WHITE);
        this.addMouseListener(this);
        this.addMouseMotionListener(this);
        this.addKeyListener(this);

        // print out all the fonts because im on linux now and i dont know what i got
        String fonts[] = GraphicsEnvironment.getLocalGraphicsEnvironment().getAvailableFontFamilyNames();

        for (int i = 0; i < fonts.length; i++) {
            System.out.println(fonts[i]);
        }

        font = new Font("FreeMono", Font.BOLD, 24);
        setFont(font);
    }

    public void paintComponent(Graphics g) {

        super.paintComponent(g);
        Graphics2D g2 = (Graphics2D) g;

        if (root != null) {
            g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
            counter = 0;
            layout(root, 0);
            drawTree(g2, root, counter);
        }

    }

    static Node parse() {
        Node n = new Node();
        int start = pos;
        while (Character.isDigit(s.charAt(pos))) pos++;
        n.val = Integer.parseInt(s.substring(start, pos));
        n.red = s.charAt(pos++) == 'R';
        if (pos < s.length() && s.charAt(pos) == '(') {
            pos++; // (
            n.left = parseChild();
            pos++; // ,
            n.right = parseChild();
            pos++; // )
        }
        return n;
    }

    static Node parseChild() {
        if (s.charAt(pos) == '-') {
            pos++;
            return null;
        }
        return parse();
    }

    static void layout(Node n, int depth) {
        if (n == null) return;
        layout(n.left, depth + 1);
        n.x = counter++;
        n.y = depth;
        layout(n.right, depth + 1);
    }

    void drawTree(Graphics2D g2, Node n, int total) {
        if (n == null) return;
        int px = (n.x + 1) * getWidth() / (total + 1);
        int py = 40 + n.y * 60;

        g2.setColor(Color.GRAY);
        if (n.left != null) {
            g2.drawLine(px, py, (n.left.x + 1) * getWidth() / (total + 1), 40 + n.left.y * 60);
        }
        if (n.right != null) {
            g2.drawLine(px, py, (n.right.x + 1) * getWidth() / (total + 1), 40 + n.right.y * 60);
        }

        drawTree(g2, n.left, total);
        drawTree(g2, n.right, total);

        int nodeRadius = 33;

        g2.setColor(n.red ? Color.RED : Color.BLACK);
        g2.fillOval(px - nodeRadius, py - nodeRadius, nodeRadius * 2, nodeRadius * 2);
        g2.setColor(Color.WHITE);
        String t = "" + n.val;
        java.awt.FontMetrics fm = g2.getFontMetrics();
        g2.drawString(t, px - fm.stringWidth(t) / 2, py + fm.getAscent() / 2 - 1);
    }

    @Override
    public void keyPressed(KeyEvent e) {
    }
    @Override
    public void keyReleased(KeyEvent e) {
    }
    @Override
    public void keyTyped(KeyEvent e) {
    }
    @Override
    public void mouseDragged(MouseEvent e) {
    }
    @Override
    public void mouseMoved(MouseEvent e) {
    }
    @Override
    public void mouseClicked(MouseEvent e) {
    }
    @Override
    public void mouseEntered(MouseEvent e) {
    }
    @Override
    public void mouseExited(MouseEvent e) {
    }
    @Override
    public void mousePressed(MouseEvent e) {
    }
    @Override
    public void mouseReleased(MouseEvent e) {
    }
    
    /* METHODS FOR CREATING JFRAME AND JPANEL */

    public Dimension getPreferredSize() {
        return new Dimension(PREF_W, PREF_H);
    }

    public static void createAndShowGUI() {
        JFrame frame = new JFrame("Red-Black Tree Viewer");
        JPanel gamePanel = new Viewer();

        frame.getContentPane().add(gamePanel);
        frame.pack();
        frame.setLocationRelativeTo(null);
        frame.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);
        frame.setVisible(true);
    }

    public static void main(String[] args) throws Exception {
        if (args.length > 0) {
            s = args[0].trim();
            pos = 0;
            Scanner sc = new Scanner(new File(s));
            s = sc.nextLine();
            sc.close();
            root = parse();
        }
        SwingUtilities.invokeLater(new Runnable() {
            public void run() {
                createAndShowGUI();
            }
        });
    }

}