<?php
set_time_limit(300);

$sudahProses = false;
$hasilProgram = "";
$daftarFileTerpakai = [];
$jumlahFileDiabaikan = 0;
$n = 4096;

if ($_SERVER["REQUEST_METHOD"] == "POST") {
    $sudahProses = true;
    $pilihanN = intval($_POST["ukuranN"]);
    $opsiValid = [64, 128, 256, 512, 1024, 2048, 4096];
    if (in_array($pilihanN, $opsiValid)) {
        $n = $pilihanN;
    }

    if (isset($_FILES["dataset"]) && count($_FILES["dataset"]["name"]) > 0) {
        $fileGabungan = "dataset_uploaded.txt";
        $handleOut = fopen($fileGabungan, "w");

        $totalUpload = count($_FILES["dataset"]["name"]);
        for ($i = 0; $i < $totalUpload; $i++) {
            if ($_FILES["dataset"]["error"][$i] == 0) {
                $namaAsli = $_FILES["dataset"]["name"][$i];
                $ekstensi = strtolower(pathinfo($namaAsli, PATHINFO_EXTENSION));

                if ($ekstensi == "edges" || $ekstensi == "txt") {
                    $daftarFileTerpakai[] = htmlspecialchars($namaAsli);
                    $isiFile = file_get_contents($_FILES["dataset"]["tmp_name"][$i]);
                    fwrite($handleOut, $isiFile . "\n");
                } else {
                    $jumlahFileDiabaikan++;
                }
            }
        }
        fclose($handleOut);

        if (count($daftarFileTerpakai) == 0) {
            $hasilProgram = "Error: Tidak ada file .edges atau .txt yang valid dari file yang dipilih.";
        } elseif (file_exists("main.exe")) {
            $perintah = "main.exe " . $n . " " . $fileGabungan . " 2>&1";
            $hasilProgram = shell_exec($perintah);
        } else {
            $hasilProgram = "Error: File main.exe tidak ditemukan. Jalankan perintah compile g++ terlebih dahulu.";
        }
    } else {
        $hasilProgram = "Error: Gagal mengunggah file dataset.";
    }
}
?>
<!DOCTYPE html>
<html lang="id">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Tubes AKA</title>
    <link rel="stylesheet" href="tampilan.css">
</head>

<body>

    <header id="beranda">
        <h1>Matrix Algorithm Analyzer</h1>
        <p>Perbandingan Algoritma Perkalian Matriks Iteratif dan Strassen</p>
    </header>

    <nav>
        <a href="#beranda">Beranda</a>
        <a href="#algoritma">Algoritma</a>
        <a href="#simulasi">Simulasi</a>
        <a href="#tentang">Tentang</a>
    </nav>

    <div class="container">

        <section class="card">
            <h2>Selamat Datang!</h2>
            <p>
                Website ini terhubung langsung dengan program C++ (<code>main.exe</code>)
                untuk menganalisis dan membandingkan performa algoritma perkalian matriks
                <b>Iteratif</b> dan <b>Strassen</b> pada dataset jejaring sosial.
            </p>
        </section>

        <section class="card" id="algoritma">
            <h2>Algoritma yang Dibandingkan</h2>

            <h3>1. Algoritma Iteratif</h3>
            <p>Menggunakan tiga perulangan bersarang untuk menghitung hasil perkalian dua matriks.</p>
            <p><b>Kompleksitas waktu: O(n³)</b></p>

            <h3>2. Algoritma Strassen</h3>
            <p>Menggunakan pendekatan Divide and Conquer dengan memecah matriks menjadi 7 perkalian sub-matriks (M1–M7).</p>
            <p><b>Kompleksitas waktu: O(n^log₂7)</b></p>
        </section>

        <section class="card" id="simulasi">
            <h2>Simulasi Perkalian Matriks (Eksekusi C++)</h2>
            <p>Pilih satu atau sekaligus semua file dataset (tekan <code>Ctrl + A</code> di folder dataset, sistem otomatis menyaring file <code>.edges</code> / <code>.txt</code>):</p>

            <form action="tampilan.php#simulasi" method="POST" enctype="multipart/form-data" style="margin-top: 15px;">
                <div style="margin-bottom: 12px;">
                    <label for="dataset"><b>1. Pilih File Dataset (Bisa Banyak File Sekaligus):</b></label><br>
                    <input type="file" id="dataset" name="dataset[]" multiple required
                        style="margin-top: 6px; padding: 6px; border: 1px solid #cbdcec; border-radius: 6px; background: #f9fbff;">
                </div>

                <div style="margin-bottom: 15px;">
                    <label for="ukuranN"><b>2. Ukuran Matriks (N):</b></label>
                    <select id="ukuranN" name="ukuranN" style="padding: 8px 12px; border-radius: 6px; border: 1px solid #cbdcec; margin-right: 10px;">
                        <option value="64" <?php if ($n == 64) echo "selected"; ?>>64 x 64</option>
                        <option value="128" <?php if ($n == 128) echo "selected"; ?>>128 x 128</option>
                        <option value="256" <?php if ($n == 256) echo "selected"; ?>>256 x 256</option>
                        <option value="512" <?php if ($n == 512) echo "selected"; ?>>512 x 512 (Untuk 0.edges)</option>
                        <option value="1024" <?php if ($n == 1024) echo "selected"; ?>>1024 x 1024</option>
                        <option value="2048" <?php if ($n == 2048) echo "selected"; ?>>2048 x 2048</option>
                        <option value="4096" <?php if ($n == 4096) echo "selected"; ?>>4096 x 4096 (Full Seluruh Dataset SNAP)</option>
                    </select>

                    <button type="submit" style="padding: 8px 18px; background-color: #173b5e; color: white; border: none; border-radius: 6px; cursor: pointer; font-weight: bold;">
                        Hitung via C++
                    </button>
                </div>
            </form>

            <?php if ($sudahProses): ?>
                <div style="background-color: #f3f6fb; padding: 15px; border-radius: 8px; margin-top: 15px;">
                    <p><b>File Graph Diproses (<?php echo count($daftarFileTerpakai); ?> file):</b> <?php echo implode(", ", $daftarFileTerpakai); ?></p>
                    <?php if ($jumlahFileDiabaikan > 0): ?>
                        <p style="font-size: 13px; color: #5b6d82;"><i>(<?php echo $jumlahFileDiabaikan; ?> file non-graph seperti .circles/.feat otomatis dilewati)</i></p>
                    <?php endif; ?>
                    <p style="margin-top: 8px;"><b>Output Eksekusi <code>main.exe</code>:</b></p>
                    <pre style="background: white; padding: 12px; border-radius: 6px; margin-top: 8px; overflow-x: auto; font-size: 14px;"><?php echo htmlspecialchars($hasilProgram); ?></pre>
                </div>
            <?php endif; ?>
        </section>

        <section class="card" id="tentang">
            <h2>Tentang Project</h2>
            <p>Project ini merupakan bagian dari Tugas Besar Analisis Kompleksitas Algoritma.</p>
            <p>Seluruh perhitungan dijalankan melalui modul <code>matriks.h</code> dan <code>matriks.cpp</code>.</p>
        </section>

    </div>

    <footer>
        Tubes Analisis Kompleksitas Algoritma<br>
        S1 Informatika - Telkom University
    </footer>

</body>
</html>