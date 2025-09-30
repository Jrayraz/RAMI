async function fetchMetrics() {
    const res = await fetch("/api/metrics");
    const metrics = await res.json();

    let table = "<table><tr><th>PID</th><th>Total Blocks</th><th>Referenced Blocks</th></tr>";
    for (const metric of metrics) {
        table += `<tr><td>${metric.pid}</td><td>${metric.total_blocks}</td><td>${metric.ref_blocks}</td></tr>`;
    }
    table += "</table>";

    document.getElementById("metrics").innerHTML = table;
}

setInterval(fetchMetrics, 5000);
fetchMetrics();
