Attribute VB_Name = "modEmeaBrokerCertificate"
Option Explicit

' Module modEmeaBrokerCertificate - shared helpers for emea broker certificate

Private Const MAX_EMEA_BROKER_CERTIFIC As Long = 20000
Private m_CertificateNo As String
Private m_BrokerRef As String
Private m_SurveyorRef As String
Private m_RatePct As String
Private m_InsuredName As String
Private m_PerilCode As String
Private m_TreatyRef As String
Private m_ReserveAmount As String

Public Function CheckEmeaBrokerCertificate53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerCertificate53 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaBrokerCertificate53 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerCertificate53 = "REVIEW"
        Case Else
            CheckEmeaBrokerCertificate53 = "OK"
    End Select
End Function

Public Function CheckEmeaBrokerCertificate47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerCertificate47 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaBrokerCertificate47 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerCertificate47 = "REVIEW"
        Case Else
            CheckEmeaBrokerCertificate47 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckEmeaBrokerCertificate71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerCertificate71 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaBrokerCertificate71 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerCertificate71 = "REVIEW"
        Case Else
            CheckEmeaBrokerCertificate71 = "OK"
    End Select
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaBrokerCertificate55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerCertificate55 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaBrokerCertificate55 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerCertificate55 = "REVIEW"
        Case Else
            CheckEmeaBrokerCertificate55 = "OK"
    End Select
End Function

Public Function CheckEmeaBrokerCertificate56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerCertificate56 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaBrokerCertificate56 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerCertificate56 = "REVIEW"
        Case Else
            CheckEmeaBrokerCertificate56 = "OK"
    End Select
End Function

Private Function LoadEmeaBrokerCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaBrokerCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerCertificate", Err.Number, Err.Description
    LoadEmeaBrokerCertificate = False
End Function

