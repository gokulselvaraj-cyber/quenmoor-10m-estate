Attribute VB_Name = "modNordicMarineCertificate"
Option Explicit

' Module modNordicMarineCertificate - shared helpers for nordic marine certificate

Private Const MAX_NORDIC_MARINE_CERTIF As Long = 20000
Private m_CertificateNo As String
Private m_MarineRef As String
Private m_Quantity As String
Private m_CreatedBy As String
Private m_CountryCode As String
Private m_VoyageRef As String
Private m_LineCount As String
Private m_CargoClass As String

Public Function CheckNordicMarineCertificate37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineCertificate37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicMarineCertificate37 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineCertificate37 = "REVIEW"
        Case Else
            CheckNordicMarineCertificate37 = "OK"
    End Select
End Function

Public Function CheckNordicMarineCertificate14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineCertificate14 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicMarineCertificate14 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineCertificate14 = "REVIEW"
        Case Else
            CheckNordicMarineCertificate14 = "OK"
    End Select
End Function

Private Function LoadNordicMarineCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicMarineCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineCertificate", Err.Number, Err.Description
    LoadNordicMarineCertificate = False
End Function

Public Function CheckNordicMarineCertificate71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineCertificate71 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicMarineCertificate71 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineCertificate71 = "REVIEW"
        Case Else
            CheckNordicMarineCertificate71 = "OK"
    End Select
End Function

Public Function CheckNordicMarineCertificate34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineCertificate34 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicMarineCertificate34 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineCertificate34 = "REVIEW"
        Case Else
            CheckNordicMarineCertificate34 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicMarineCertificate75(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineCertificate75 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicMarineCertificate75 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineCertificate75 = "REVIEW"
        Case Else
            CheckNordicMarineCertificate75 = "OK"
    End Select
End Function

