"""
Télécharge MNIST avec torchvision, puis en exporte une partie au format PGM texte (P2).

- Les fichiers d'origine restent dans <root>/MNIST/raw : PyTorch les relit
  directement avec datasets.MNIST(root=<root>, download=False).
- Les images exportées sont rangées dans <out>/train et <out>/test, sous le nom
  <chiffre>_<numéro>.pgm, par exemple 7_00042.pgm.
- Chaque dossier contient aussi un fichier index.txt, avec une ligne par image :
  son nom de fichier, puis son chiffre, par exemple « 7_00042.pgm 7 ».
  Il suffit de lire ce fichier pour charger toutes les images, sans parcourir le dossier.
"""

import argparse
import os

from torchvision import datasets


def export(dataset, out_dir, count):
    os.makedirs(out_dir, exist_ok=True)
    count = min(count, len(dataset))
    skipped = 0
    index_lines = []
    for index in range(count):
        label = dataset.targets[index].item()   # l'étiquette, sans charger l'image
        name = f"{label}_{index:05d}.pgm"
        index_lines.append(f"{name} {label}\n")
        path = os.path.join(out_dir, name)
        if os.path.exists(path):                # déjà exportée : on ne la réécrit pas
            skipped += 1
            continue

        image, _ = dataset[index]               # image PIL 28 x 28 en niveaux de gris
        width, height = image.size
        pixels = image.tobytes()                # un octet par pixel, ligne après ligne

        with open(path, "w", newline="\n") as f:
            f.write(f"P2\n{width} {height}\n255\n")
            for y in range(height):
                row = pixels[y * width:(y + 1) * width]
                f.write(" ".join(str(value) for value in row) + "\n")

    # L'index est toujours réécrit en entier : il reste juste même si le nombre d'images change
    with open(os.path.join(out_dir, "index.txt"), "w", newline="\n") as f:
        f.writelines(index_lines)
    print(f"{count - skipped} images exportées dans {out_dir} ({skipped} déjà présentes)")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--root", required=True, help="dossier des fichiers MNIST d'origine")
    parser.add_argument("--out", required=True, help="dossier des images PGM")
    parser.add_argument("--train", type=int, default=10000, help="nombre d'images d'entraînement")
    parser.add_argument("--test", type=int, default=2000, help="nombre d'images de test")
    args = parser.parse_args()

    train = datasets.MNIST(root=args.root, train=True, download=True)
    test = datasets.MNIST(root=args.root, train=False, download=True)

    export(train, os.path.join(args.out, "train"), args.train)
    export(test, os.path.join(args.out, "test"), args.test)


if __name__ == "__main__":
    main()