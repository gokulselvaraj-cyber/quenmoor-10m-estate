Attribute VB_Name = "modAmerHullCertificate"
Option Explicit

' Module modAmerHullCertificate - shared helpers for amer hull certificate

Private Const MAX_AMER_HULL_CERTIFICAT As Long = 20000
Private m_CertificateNo As String
Private m_HullRef As String
Private m_GrossWeightKg As String
Private m_CargoClass As String
Private m_Quantity As String
Private m_ReserveAmount As String
Private m_GrossAmount As String
Private m_PerilCode As String

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Public Function CheckAmerHullCertificate11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullCertificate11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerHullCertificate11 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullCertificate11 = "REVIEW"
        Case Else
            CheckAmerHullCertificate11 = "OK"
    End Select
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerHullCertificate17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullCertificate17 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerHullCertificate17 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullCertificate17 = "REVIEW"
        Case Else
            CheckAmerHullCertificate17 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadAmerHullCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerHullCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullCertificate", Err.Number, Err.Description
    LoadAmerHullCertificate = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerHullCertificate172(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullCertificate172 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerHullCertificate172 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullCertificate172 = "REVIEW"
        Case Else
            CheckAmerHullCertificate172 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerHullCertificate87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullCertificate87 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerHullCertificate87 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullCertificate87 = "REVIEW"
        Case Else
            CheckAmerHullCertificate87 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

