<?php
session_start();
set_time_limit(300);

if (!isset($_SESSION["riwayat"])) {
    $_SESSION["riwayat"] = [];
}
if (!isset($_SESSION["dataset_aktif"])) {
    $_SESSION["dataset_aktif"] = "";
}

$sudahProses = false;
$hasilProgram = "";
$namaFile = $_SESSION["dataset_aktif"];
$n = 128;
$waktuIteratif = 0;
$waktuStrassen = 0;
$adaDataBaru = false;
$fileSementara = "dataset_uploaded.txt";

if ($_SERVER["REQUEST_METHOD"] == "POST") {
    if (isset($_POST["reset_grafik"])) {
        $_SESSION["riwayat"] = [];
    } else {
        $sudahProses = true;
        $pilihanN = intval($_POST["ukuranN"]);
        $opsiValid = [16, 32, 64, 128, 256, 512, 1024, 2048, 4096];
        if (in_array($pilihanN, $opsiValid)) {
            $n = $pilihanN;
        }

        $fileSiap = false;

        if (isset($_FILES["dataset"]) && $_FILES["dataset"]["error"] == 0) {
            $namaBaru = htmlspecialchars($_FILES["dataset"]["name"]);
            if (move_uploaded_file($_FILES["dataset"]["tmp_name"], $fileSementara)) {
                if ($_SESSION["dataset_aktif"] !== "" && $_SESSION["dataset_aktif"] !== $namaBaru) {
                    $_SESSION["riwayat"] = [];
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
                $hasilProgram = shell_exec($perintah);

                $terbacaIter = preg_match('/Waktu Iteratif[^:]*:\s*([0-9.]+)/', $hasilProgram, $matchIter);
                $terbacaStras = preg_match('/Waktu Strassen[^:]*:\s*([0-9.]+)/', $hasilProgram, $matchStras);

                if ($terbacaIter && $terbacaStras) {
                    $waktuIteratif = floatval($matchIter[1]);
                    $waktuStrassen = floatval($matchStras[1]);
                    $adaDataBaru = true;

                    $_SESSION["riwayat"][$n] = [
                        "label" => $n . "x" . $n,
                        "iteratif" => $waktuIteratif,
                        "strassen" => $waktuStrassen
                    ];
                    ksort($_SESSION["riwayat"]);
                }
            } else {
                $hasilProgram = "Error: File main.exe tidak ditemukan.";
            }
        }
    }
}

$dataGrafik = array_values($_SESSION["riwayat"]);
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
        <p>Perbandingan Algoritma Perkalian Matriks Iteratif dan Strassen</p>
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
            <p>Unggah file dataset (<code>0.edges</code> atau <code>dataset.txt</code>) lalu pilih berbagai ukuran <b>N</b> secara bergantian untuk memperbarui grafik:</p>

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
                        <h3 style="margin: 0; color: #173b5e;">Visualisasi Perbandingan Waktu Eksekusi (ms)</h3>
                        <form action="tampilan.php#simulasi" method="POST" style="margin: 0;">
                            <button type="submit" name="reset_grafik" value="1"
                                style="padding: 6px 12px; background-color: #c0392b; color: white; border: none; border-radius: 5px; cursor: pointer; font-size: 12px;">
                                Reset Grafik
                            </button>
                        </form>
                    </div>

                    <?php if ($adaDataBaru): ?>
                        <div style="margin-bottom: 30px;">
                            <p style="font-size: 14px; margin-bottom: 8px;"><b>A. Perbandingan Langsung Ukuran <?php echo $n . " x " . $n; ?>:</b></p>
                            <canvas id="grafikBar" height="100"></canvas>
                        </div>
                    <?php endif; ?>

                    <div>
                        <p style="font-size: 14px; margin-bottom: 8px;"><b>B. Grafik Tren Pertumbuhan Waktu Berdasarkan Ukuran Matriks (N):</b></p>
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

        const canvasBar = document.getElementById('grafikBar');
        if (canvasBar) {
            new Chart(canvasBar, {
                type: 'bar',
                data: {
                    labels: ['Iteratif O(n³)', 'Strassen O(n^2.81)'],
                    datasets: [{
                        label: 'Waktu Eksekusi (ms)',
                        data: [<?php echo $waktuIteratif; ?>, <?php echo $waktuStrassen; ?>],
                        backgroundColor: ['#1f6feb', '#e67e22'],
                        borderRadius: 6
                    }]
                },
                options: {
                    responsive: true,
                    plugins: { legend: { display: false } },
                    scales: {
                        y: {
                            beginAtZero: true,
                            title: { display: true, text: 'Waktu (milidetik)' }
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
                    scales: {
                        x: {
                            title: { display: true, text: 'Ukuran Matriks (N x N)' }
                        },
                        y: {
                            beginAtZero: true,
                            title: { display: true, text: 'Waktu Eksekusi (ms)' }
                        }
                    }
                }
            });
        }
    </script>
    <?php endif; ?>

</body>
</html>