g++ main.cpp Game.cpp Player.cpp -o battleships.exe
if ($LASTEXITCODE -eq 0) {
    Write-Host "Kompilace byla uspesna!" -ForegroundColor Green
} else {
    Write-Host "Chyba pri kompilaci." -ForegroundColor Red
}
