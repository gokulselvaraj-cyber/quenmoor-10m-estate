Attribute VB_Name = "modEmeaHullCertificate"
Option Explicit

' Module modEmeaHullCertificate - shared helpers for emea hull certificate

Private Const MAX_EMEA_HULL_CERTIFICAT As Long = 500
Private m_CertificateNo As String
Private m_HullRef As String
Private m_DeductibleAmount As String
Private m_SurveyorRef As String
Private m_BrokerRef As String
Private m_ReserveAmount As String
Private m_SettlementDate As String
Private m_StatusCode As String

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullCertificate56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullCertificate56 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate56 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate56 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaHullCertificate92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullCertificate92 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate92 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate92 = "OK"
    End Select
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullCertificate88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate88 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullCertificate88 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate88 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate88 = "OK"
    End Select
End Function

Public Function CheckEmeaHullCertificate94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate94 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullCertificate94 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate94 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate94 = "OK"
    End Select
End Function

Public Function CheckEmeaHullCertificate93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullCertificate93 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate93 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate93 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaHullCertificate83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullCertificate83 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate83 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate83 = "OK"
    End Select
End Function

Public Function CheckEmeaHullCertificate15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullCertificate15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullCertificate15 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullCertificate15 = "REVIEW"
        Case Else
            CheckEmeaHullCertificate15 = "OK"
    End Select
End Function

Private Function LoadEmeaHullCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadEmeaHullCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullCertificate", Err.Number, Err.Description
    LoadEmeaHullCertificate = False
End Function

