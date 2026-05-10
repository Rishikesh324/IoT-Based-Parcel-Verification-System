@echo off
echo ==========================================================
echo        IoT PROJECT RESTRUCTURING & DEPLOYMENT SYSTEM
echo ==========================================================
echo.

echo [1/4] Creating directories...
if not exist assets mkdir assets
if not exist docs mkdir docs
if not exist firmware mkdir firmware
echo Done.
echo.

echo [2/4] Reorganizing files into workspace...
:: Moving project code
if exist Project\sketch_apr12a xcopy /E /I /Y "Project\sketch_apr12a" "firmware\sketch_apr12a"
:: Moving images
move /Y "*.png" assets\ >nul 2>&1
move /Y "*.jpg" assets\ >nul 2>&1
move /Y "*.jpeg" assets\ >nul 2>&1
:: Moving docs
move /Y "*.pdf" docs\ >nul 2>&1
move /Y "*.tex" docs\ >nul 2>&1
move /Y "*.docx" docs\ >nul 2>&1
:: Cleaning up original Project dir
if exist Project rmdir /S /Q Project
echo Organization completed.
echo.

echo [3/4] Initializing Git Repository...
git init
git checkout -b main
git add .
git commit -m "Initial commit: Professionalize IoT Parcel Verification System repository structure"
echo.

echo [4/4] Pushing code to GitHub...
git remote remove origin >nul 2>&1
git remote add origin https://github.com/Rishikesh324/IoT-Based-Parcel-Verification-System.git
git push -u origin main --force
echo.

echo ==========================================================
echo                     OPERATION COMPLETED!
echo ==========================================================
echo Your project has been restructured and pushed to GitHub successfully.
echo You can close this terminal window now.
pause
