Attribute VB_Name = "modIberiaCargoCertificate"
Option Explicit

' Module modIberiaCargoCertificate - shared helpers for iberia cargo certificate

Private Const MAX_IBERIA_CARGO_CERTIFI As Long = 5000
Private m_CertificateNo As String
Private m_CargoRef As String
Private m_NetAmount As String
Private m_VesselName As String
Private m_ExpiryDate As String
Private m_CountryCode As String
Private m_SurveyorRef As String
Private m_GrossWeightKg As String

Private Function LoadIberiaCargoCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadIberiaCargoCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoCertificate", Err.Number, Err.Description
    LoadIberiaCargoCertificate = False
End Function

Public Function CheckIberiaCargoCertificate42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoCertificate42 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoCertificate42 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoCertificate42 = "REVIEW"
        Case Else
            CheckIberiaCargoCertificate42 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadIberiaCargoCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoCertificate2", Err.Number, Err.Description
    LoadIberiaCargoCertificate2 = False
End Function

Private Function LoadIberiaCargoCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadIberiaCargoCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoCertificate3", Err.Number, Err.Description
    LoadIberiaCargoCertificate3 = False
End Function

Public Function CheckIberiaCargoCertificate26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoCertificate26 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaCargoCertificate26 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoCertificate26 = "REVIEW"
        Case Else
            CheckIberiaCargoCertificate26 = "OK"
    End Select
End Function

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCertificateNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo2 = ""
        Exit Function
    End If
    FormatCertificateNo2 = Trim$(CStr(v))
End Function

