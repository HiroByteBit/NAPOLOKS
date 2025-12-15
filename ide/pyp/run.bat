@echo off

set PATH=.\input.pyp
@REM echo Compiling %PATH%


.\pyp.exe %PATH%
@REM if errorlevel 1 (
@REM     echo file %PATH% not found!!
@REM     exit /b 1
@REM )
exit /b 1