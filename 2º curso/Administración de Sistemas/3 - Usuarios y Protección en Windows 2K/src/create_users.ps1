# Script para automatizar la creación de usuarios en Active Directory desde un archivo CSV
# Parámetros:
#   -Path: Ruta al archivo CSV con los datos de usuarios
#   -Domain: Dominio donde se crearán los usuarios (padre o hijo)

param(
  [Parameter(Mandatory=$true)]
  [string]$Path,

  [Parameter(Mandatory=$true)]
  [ValidateSet("bosque.lan", "hijo.bosque.lan")]
  [string]$Domain
)

Import-Module ActiveDirectory

$HomeDrive = "N:"
$HomePathBase = "\\FILESERVER-LM11\Casa"
$DefaultPasswordPolicy = "PasswordNeverExpires"

# Leer CSV y procesar cada línea manualmente
$CSVData = Get-Content $Path | ForEach-Object {
  $line = $_.Split(',')
  [PSCustomObject]@{
    nombre_usuario      = $line[0].Trim()
    unidad_organizativa = $line[1].Trim()
    grupos             = $line[2..($line.Length - 1)] | ForEach-Object { $_.Trim() }
  }
}

foreach ($User in $CSVData) {
  $Username = $User.nombre_usuario
  $OU = $User.unidad_organizativa
  $Groups = $User.grupos | Where-Object { $_ -ne "" }

  if (Get-ADUser -Filter {SamAccountName -eq $Username} -Server $Domain) {
    Write-Host "El usuario $Username ya existe en el dominio $Domain. Se omite." -ForegroundColor Yellow
    continue
  }

  $DomainParts = $Domain.Split('.')
  $DomainPath = if ($DomainParts.Count -eq 3) {
    "DC=$($DomainParts[0]),DC=$($DomainParts[1]),DC=$($DomainParts[2])"
  } else {
    "DC=$($DomainParts[0]),DC=$($DomainParts[1])"
  }

  if (-not (Get-ADOrganizationalUnit -Filter "Name -eq '$OU'" -SearchBase $DomainPath -Server $Domain)) {
    try {
      New-ADOrganizationalUnit -Name $OU -Path $DomainPath -ProtectedFromAccidentalDeletion $false -Server $Domain
      Write-Host "Se ha creado la OU $OU en el dominio $Domain" -ForegroundColor Green
    } catch {
      Write-Host ("Error al crear la OU $OU : " + $_) -ForegroundColor Red
      continue
    }
  }

  $UserProperties = @{
    SamAccountName       = $Username
    UserPrincipalName    = "$Username@$Domain"
    Name                 = $Username
    Path                 = "OU=$OU,$DomainPath"
    AccountPassword      = ConvertTo-SecureString -AsPlainText $Username -Force
    Enabled              = $true
    PasswordNeverExpires = $true
    ChangePasswordAtLogon= $false
    HomeDrive            = $HomeDrive
    HomeDirectory        = "$HomePathBase\$Username"
    Server               = $Domain
  }

  try {
    New-ADUser @UserProperties
    Write-Host "Usuario $Username creado correctamente en OU $OU" -ForegroundColor Green

    $HomeFolderPath = "$HomePathBase\$Username"
    if (-not (Test-Path $HomeFolderPath)) {
      New-Item -ItemType Directory -Path $HomeFolderPath | Out-Null
      $Acl = Get-Acl $HomeFolderPath
      $UserSID = (Get-ADUser $Username -Server $Domain).SID
      $AccessRule = New-Object System.Security.AccessControl.FileSystemAccessRule(
        $UserSID, "FullControl", "ContainerInherit,ObjectInherit", "None", "Allow"
      )
      $Acl.AddAccessRule($AccessRule)
      Set-Acl -Path $HomeFolderPath -AclObject $Acl
    }

    foreach ($Group in $Groups) {
      if (-not (Get-ADGroup -Filter {Name -eq $Group} -Server $Domain)) {
        New-ADGroup -Name $Group -GroupScope Global -Path "OU=$OU,$DomainPath" -Server $Domain
        Write-Host "Grupo $Group creado en OU $OU" -ForegroundColor Green
      }
      Add-ADGroupMember -Identity $Group -Members $Username -Server $Domain
      Write-Host "Usuario $Username añadido al grupo $Group" -ForegroundColor Green
    }
  } catch {
    Write-Host ("Error al crear el usuario $Username : $_") -ForegroundColor Red
  }
}

Write-Host "Proceso de creación de usuarios completado." -ForegroundColor Cyan
