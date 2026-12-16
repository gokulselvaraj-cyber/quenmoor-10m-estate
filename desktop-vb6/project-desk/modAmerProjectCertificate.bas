Attribute VB_Name = "modAmerProjectCertificate"
Option Explicit

' Module modAmerProjectCertificate - shared helpers for amer project certificate

Private Const MAX_AMER_PROJECT_CERTIFI As Long = 5000
Private m_CertificateNo As String
Private m_ProjectRef As String
Private m_SettlementDate As String
Private m_CargoClass As String
Private m_Priority As String
Private m_ReserveAmount As String
Private m_StatusCode As String
Private m_CancelledFlag As String

Private Function LoadAmerProjectCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerProjectCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectCertificate", Err.Number, Err.Description
    LoadAmerProjectCertificate = False
End Function

Private Function LoadAmerProjectCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerProjectCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectCertificate2", Err.Number, Err.Description
    LoadAmerProjectCertificate2 = False
End Function

Public Function CheckAmerProjectCertificate98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectCertificate98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerProjectCertificate98 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectCertificate98 = "REVIEW"
        Case Else
            CheckAmerProjectCertificate98 = "OK"
    End Select
End Function

Public Function CheckAmerProjectCertificate12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectCertificate12 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerProjectCertificate12 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectCertificate12 = "REVIEW"
        Case Else
            CheckAmerProjectCertificate12 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectCertificate89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectCertificate89 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerProjectCertificate89 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectCertificate89 = "REVIEW"
        Case Else
            CheckAmerProjectCertificate89 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectCertificate21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectCertificate21 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectCertificate21 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectCertificate21 = "REVIEW"
        Case Else
            CheckAmerProjectCertificate21 = "OK"
    End Select
End Function

Public Function CheckAmerProjectCertificate20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectCertificate20 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerProjectCertificate20 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectCertificate20 = "REVIEW"
        Case Else
            CheckAmerProjectCertificate20 = "OK"
    End Select
End Function

Private Function LoadAmerProjectCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerProjectCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectCertificate3", Err.Number, Err.Description
    LoadAmerProjectCertificate3 = False
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Private Function LoadAmerProjectCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerProjectCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectCertificate4", Err.Number, Err.Description
    LoadAmerProjectCertificate4 = False
End Function

