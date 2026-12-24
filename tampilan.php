<?php
session_start();
set_time_limit(300);

if (!isset($_SESSION["riwayat_operasi"])) {
    $_SESSION["riwayat_operasi"] = [];
}
if (!isset($_SESSION["dataset_aktif"])) {
    $_SESSION["dataset_aktif"] = "";
}

$sudahProses = false;
$hasilProgram = "";
$namaFile = $_SESSION["dataset_aktif"];
$n = 128;

$mulIteratif = 0;
$addIteratif = 0;
$totalIteratif = 0;

$mulStrassen = 0;
$addStrassen = 0;
$totalStrassen = 0;

$selisihOperasi = 0;
$hasilSamaTeks = "";
$adaDataBaru = false;
$fileSementara = "dataset_uploaded.txt";

if ($_SERVER["REQUEST_METHOD"] == "POST") {
    if (isset($_POST["reset_grafik"])) {
        $_SESSION["riwayat_operasi"] = [];
    } else {
        $sudahProses = true;
        $pilihanN = isset($_POST["ukuranN"]) ? intval($_POST["ukuranN"]) : 128;
        $opsiValid = [16, 32, 64, 128, 256, 512];
        if (in_array($pilihanN, $opsiValid)) {
            $n = $pilihanN;
        }

        $fileSiap = false;

        if (isset($_FILES["dataset"]) && $_FILES["dataset"]["error"] == 0) {
            $namaBaru = htmlspecialchars($_FILES["dataset"]["name"]);
            if (move_uploaded_file($_FILES["dataset"]["tmp_name"], $fileSementara)) {
                if ($_SESSION["dataset_aktif"] !== "" && $_SESSION["dataset_aktif"] !== $namaBaru) {
                    $_SESSION["riwayat_operasi"] = [];
                }
                $_SESSION["dataset_aktif"] = $namaBaru;
                $namaFile = $namaBaru;
                $fileSiap = true;
            } else {
                $hasilProgram = "Error: Gagal menyimpan file dataset sementara.";
            }
        } elseif (file_exists($fileSementara) && $_SESSION["dataset_aktif"] !== "") {
            $namaFile = $_SESSION["dataset_aktif"];
            $fileSiap = true;
        } else {
            $hasilProgram = "Error: Silakan pilih file dataset terlebih dahulu.";
        }

        if ($fileSiap) {
            if (file_exists("main.exe")) {
                $perintah = "main.exe " . $n . " " . $fileSementara . " 2>&1";
                $outputMentah = shell_exec($perintah);

                if ($outputMentah === null) {
                    $hasilProgram = "Error: Gagal menjalankan main.exe.";
                } else {
                    $hasilProgram = $outputMentah;

                    $terbacaMulIter = preg_match('/Perkalian Iteratif\s*:\s*(\d+)/', $hasilProgram, $matchMulIter);
                    $terbacaAddIter = preg_match('/Tambah\/Kurang Iteratif\s*:\s*(\d+)/', $hasilProgram, $matchAddIter);
                    $terbacaIter = preg_match('/Total Operasi Iteratif\s*:\s*(\d+)/', $hasilProgram, $matchIter);

                    $terbacaMulStras = preg_match('/Perkalian Strassen\s*:\s*(\d+)/', $hasilProgram, $matchMulStras);
                    $terbacaAddStras = preg_match('/Tambah\/Kurang Strassen\s*:\s*(\d+)/', $hasilProgram, $matchAddStras);
                    $terbacaStras = preg_match('/Total Operasi Strassen\s*:\s*(\d+)/', $hasilProgram, $matchStras);

                    $terbacaSelisih = preg_match('/Selisih Total Operasi\s*:\s*(\d+)/', $hasilProgram, $matchSelisih);
                    $terbacaSama = preg_match('/Hasil kedua algoritma\s*:\s*(sama|berbeda)/i', $hasilProgram, $matchSama);

                    if ($terbacaIter && $terbacaStras) {
                        $mulIteratif = $terbacaMulIter ? intval($matchMulIter[1]) : 0;
                        $addIteratif = $terbacaAddIter ? intval($matchAddIter[1]) : 0;
                        $totalIteratif = intval($matchIter[1]);

                        $mulStrassen = $terbacaMulStras ? intval($matchMulStras[1]) : 0;
                        $addStrassen = $terbacaAddStras ? intval($matchAddStras[1]) : 0;
                        $totalStrassen = intval($matchStras[1]);

                        $selisihOperasi = $terbacaSelisih
                            ? intval($matchSelisih[1])
                            : abs($totalIteratif - $totalStrassen);
                        $hasilSamaTeks = $terbacaSama ? strtolower($matchSama[1]) : "";
                        $adaDataBaru = true;

                        $_SESSION["riwayat_operasi"][$n] = [
                            "label" => $n . "x" . $n,
                            "iteratif" => $totalIteratif,
                            "strassen" => $totalStrassen,
                            "mul_iteratif" => $mulIteratif,
                            "add_iteratif" => $addIteratif,
                            "mul_strassen" => $mulStrassen,
                            "add_strassen" => $addStrassen
                        ];
                        ksort($_SESSION["riwayat_operasi"]);
                    }
                }
            } else {
                $hasilProgram = "Error: File main.exe tidak ditemukan.";
            }
        }
    }
}

$dataGrafik = array_values($_SESSION["riwayat_operasi"]);
?>
<!DOCTYPE html>
<html lang="id">

<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Tubes AKA - Analisis Matriks</title>
    <link rel="stylesheet" href="tampilan.css">
    <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
</head>

<body>

    <header id="beranda">
        <h1>Matrix Algorithm Analyzer</h1>
        <p>Perbandingan Jumlah Operasi Dasar Perkalian Matriks Iteratif dan Strassen</p>
    </header>

    <nav>
        <a href="#beranda">Beranda</a>
        <a href="#algoritma">Algoritma</a>
        <a href="#simulasi">Simulasi & Grafik</a>
        <a href="#tentang">Tentang</a>
    </nav>

    <div class="container">

        <section class="card">
            <h2>Selamat Datang!</h2>
            <p>
                Website ini terhubung langsung dengan program C++ (<code>main.exe</code>)
                untuk menganalisis dan membandingkan kompleksitas algoritma perkalian matriks
                <b>Iteratif</b> dan <b>Strassen</b> berdasarkan <b>jumlah operasi dasar aritmetika</b>
                (perkalian serta penjumlahan/pengurangan) pada dataset jejaring sosial.
            </p>
        </section>

        <section class="card" id="algoritma">
            <h2>Algoritma yang Dibandingkan</h2>

            <h3>1. Algoritma Iteratif</h3>
            <p>Menggunakan tiga perulangan bersarang untuk menghitung hasil perkalian dua matriks.</p>
            <p><b>Kompleksitas teoretis: O(n³)</b></p>

            <h3>2. Algoritma Strassen</h3>
            <p>Menggunakan pendekatan Divide and Conquer dengan memecah matriks menjadi 7 perkalian sub-matriks (M1–M7).</p>
            <p><b>Kompleksitas teoretis: O(n<sup>log₂7</sup>) ≈ O(n<sup>2.81</sup>)</b></p>
        </section>

        <section class="card" id="simulasi">
            <h2>Simulasi Perkalian Matriks (Eksekusi C++)</h2>
            <p>Unggah file dataset (<code>0.edges</code> atau <code>dataset.txt</code>) lalu pilih berbagai ukuran <b>N</b> secara bergantian untuk memperbarui grafik jumlah operasi:</p>

            <form action="tampilan.php#simulasi" method="POST" enctype="multipart/form-data" style="margin-top: 15px;">
                <div style="margin-bottom: 12px;">
                    <label for="dataset"><b>1. Pilih File Dataset (.edges / .txt):</b></label><br>
                    <input type="file" id="dataset" name="dataset" <?php if ($namaFile === "") echo "required"; ?>
                        style="margin-top: 6px; padding: 6px; border: 1px solid #cbdcec; border-radius: 6px; background: #f9fbff;">
                    <?php if ($namaFile !== ""): ?>
                        <p style="font-size: 13px; color: #286b9e; margin-top: 4px;">
                            Dataset tersimpan: <b><?php echo $namaFile; ?></b> (bisa langsung ganti ukuran N tanpa pilih ulang file)
                        </p>
                    <?php endif; ?>
                </div>

                <div style="margin-bottom: 15px;">
                    <label for="ukuranN"><b>2. Ukuran Matriks (N):</b></label>
                    <select id="ukuranN" name="ukuranN" style="padding: 8px 12px; border-radius: 6px; border: 1px solid #cbdcec; margin-right: 10px;">
                        <option value="16" <?php if ($n == 16) echo "selected"; ?>>16 x 16</option>
                        <option value="32" <?php if ($n == 32) echo "selected"; ?>>32 x 32</option>
                        <option value="64" <?php if ($n == 64) echo "selected"; ?>>64 x 64</option>
                        <option value="128" <?php if ($n == 128) echo "selected"; ?>>128 x 128</option>
                        <option value="256" <?php if ($n == 256) echo "selected"; ?>>256 x 256</option>
                        <option value="512" <?php if ($n == 512) echo "selected"; ?>>512 x 512 (Full Padding Dataset)</option>
                    </select>

                    <button type="submit" style="padding: 8px 18px; background-color: #173b5e; color: white; border: none; border-radius: 6px; cursor: pointer; font-weight: bold;">
                        Hitung via C++
                    </button>
                </div>
            </form>

            <?php if ($sudahProses): ?>
                <div style="background-color: #f3f6fb; padding: 15px; border-radius: 8px; margin-top: 15px;">
                    <p><b>File Dataset:</b> <?php echo $namaFile; ?></p>
                    <p style="margin-top: 8px;"><b>Output Eksekusi <code>main.exe</code>:</b></p>
                    <pre style="background: white; padding: 12px; border-radius: 6px; margin-top: 8px; overflow-x: auto; font-size: 14px;"><?php echo htmlspecialchars($hasilProgram); ?></pre>
                </div>
            <?php endif; ?>

            <?php if (count($dataGrafik) > 0): ?>
                <div style="background-color: #ffffff; border: 1px solid #d7e3f1; padding: 20px; border-radius: 8px; margin-top: 20px;">
                    <div style="display: flex; justify-content: space-between; align-items: center; margin-bottom: 15px;">
                        <h3 style="margin: 0; color: #173b5e;">Visualisasi Perbandingan Jumlah Operasi Dasar</h3>
                        <form action="tampilan.php#simulasi" method="POST" style="margin: 0;">
                            <button type="submit" name="reset_grafik" value="1"
                                style="padding: 6px 12px; background-color: #c0392b; color: white; border: none; border-radius: 5px; cursor: pointer; font-size: 12px;">
                                Reset Grafik
                            </button>
                        </form>
                    </div>

                    <?php if ($adaDataBaru): ?>
                        <div style="overflow-x: auto; margin-bottom: 20px;">
                            <table style="width: 100%; border-collapse: collapse; font-size: 14px;">
                                <thead>
                                    <tr style="background-color: #173b5e; color: white;">
                                        <th style="padding: 10px; text-align: left; border: 1px solid #d7e3f1;">Algoritma (<?php echo $n . " x " . $n; ?>)</th>
                                        <th style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;">Perkalian</th>
                                        <th style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;">Tambah / Kurang</th>
                                        <th style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;">Total Operasi</th>
                                    </tr>
                                </thead>
                                <tbody>
                                    <tr>
                                        <td style="padding: 10px; border: 1px solid #d7e3f1;"><b>Iteratif O(n³)</b></td>
                                        <td style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;"><?php echo number_format($mulIteratif, 0, ',', '.'); ?></td>
                                        <td style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;"><?php echo number_format($addIteratif, 0, ',', '.'); ?></td>
                                        <td style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;"><b><?php echo number_format($totalIteratif, 0, ',', '.'); ?></b></td>
                                    </tr>
                                    <tr style="background-color: #f9fbff;">
                                        <td style="padding: 10px; border: 1px solid #d7e3f1;"><b>Strassen (Divide &amp; Conquer)</b></td>
                                        <td style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;"><?php echo number_format($mulStrassen, 0, ',', '.'); ?></td>
                                        <td style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;"><?php echo number_format($addStrassen, 0, ',', '.'); ?></td>
                                        <td style="padding: 10px; text-align: right; border: 1px solid #d7e3f1;"><b><?php echo number_format($totalStrassen, 0, ',', '.'); ?></b></td>
                                    </tr>
                                </tbody>
                            </table>
                            <p style="font-size: 13px; color: #24344d; margin-top: 8px;">
                                Selisih total operasi: <b><?php echo number_format($selisihOperasi, 0, ',', '.'); ?> operasi</b>
                                <?php if ($hasilSamaTeks !== ""): ?>
                                    | Validasi hasil kedua algoritma: <b><?php echo htmlspecialchars($hasilSamaTeks); ?></b>
                                <?php endif; ?>
                            </p>
                        </div>

                        <div style="margin-bottom: 30px;">
                            <p style="font-size: 14px; margin-bottom: 8px;"><b>A. Perbandingan Operasi pada Ukuran <?php echo $n . " x " . $n; ?>:</b></p>
                            <canvas id="grafikBar" height="110"></canvas>
                        </div>
                    <?php endif; ?>

                    <div>
                        <p style="font-size: 14px; margin-bottom: 8px;"><b>B. Grafik Tren Pertumbuhan Total Operasi Berdasarkan Ukuran Matriks (N):</b></p>
                        <canvas id="grafikLine" height="120"></canvas>
                    </div>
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

    <?php if (count($dataGrafik) > 0): ?>
    <script>
        const riwayatData = <?php echo json_encode($dataGrafik); ?>;
        const labelsN = riwayatData.map(item => item.label);
        const dataIteratif = riwayatData.map(item => item.iteratif);
        const dataStrassen = riwayatData.map(item => item.strassen);

        const formatAngka = (val) => Number(val).toLocaleString('id-ID');

        const canvasBar = document.getElementById('grafikBar');
        if (canvasBar) {
            new Chart(canvasBar, {
                type: 'bar',
                data: {
                    labels: ['Perkalian', 'Tambah / Kurang', 'Total Operasi'],
                    datasets: [
                        {
                            label: 'Iteratif O(n³)',
                            data: [<?php echo $mulIteratif; ?>, <?php echo $addIteratif; ?>, <?php echo $totalIteratif; ?>],
                            backgroundColor: '#1f6feb',
                            borderRadius: 6
                        },
                        {
                            label: 'Strassen (Divide & Conquer)',
                            data: [<?php echo $mulStrassen; ?>, <?php echo $addStrassen; ?>, <?php echo $totalStrassen; ?>],
                            backgroundColor: '#e67e22',
                            borderRadius: 6
                        }
                    ]
                },
                options: {
                    responsive: true,
                    plugins: {
                        tooltip: {
                            callbacks: {
                                label: (ctx) => ctx.dataset.label + ': ' + formatAngka(ctx.parsed.y) + ' operasi'
                            }
                        }
                    },
                    scales: {
                        y: {
                            beginAtZero: true,
                            title: { display: true, text: 'Jumlah Operasi Dasar' },
                            ticks: { callback: (value) => formatAngka(value) }
                        }
                    }
                }
            });
        }

        const canvasLine = document.getElementById('grafikLine');
        if (canvasLine) {
            new Chart(canvasLine, {
                type: 'line',
                data: {
                    labels: labelsN,
                    datasets: [
                        {
                            label: 'Iteratif O(n³)',
                            data: dataIteratif,
                            borderColor: '#1f6feb',
                            backgroundColor: '#1f6feb',
                            tension: 0.2,
                            borderWidth: 3,
                            pointRadius: 5
                        },
                        {
                            label: 'Strassen (Divide & Conquer)',
                            data: dataStrassen,
                            borderColor: '#e67e22',
                            backgroundColor: '#e67e22',
                            tension: 0.2,
                            borderWidth: 3,
                            pointRadius: 5
                        }
                    ]
                },
                options: {
                    responsive: true,
                    plugins: {
                        tooltip: {
                            callbacks: {
                                label: (ctx) => ctx.dataset.label + ': ' + formatAngka(ctx.parsed.y) + ' operasi'
                            }
                        }
                    },
                    scales: {
                        x: {
                            title: { display: true, text: 'Ukuran Matriks (N x N)' }
                        },
                        y: {
                            beginAtZero: true,
                            title: { display: true, text: 'Total Operasi Dasar' },
                            ticks: { callback: (value) => formatAngka(value) }
                        }
                    }
                }
            });
        }
    </script>
    <?php endif; ?>

</body>
</html>