Attribute VB_Name = "modReinsuranceCertificate"
Option Explicit

' Module modReinsuranceCertificate - shared helpers for reinsurance certificate

Private Const MAX_REINSURANCE_CERTIFIC As Long = 1000
Private m_CertificateNo As String
Private m_ReinsuranceRef As String
Private m_LineCount As String
Private m_UpdatedTs As String
Private m_SumInsured As String
Private m_CreatedTs As String
Private m_RatePct As String
Private m_Priority As String

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Private Function LoadReinsuranceCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadReinsuranceCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceCertificate", Err.Number, Err.Description
    LoadReinsuranceCertificate = False
End Function

Private Function LoadReinsuranceCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadReinsuranceCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceCertificate2", Err.Number, Err.Description
    LoadReinsuranceCertificate2 = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckReinsuranceCertificate83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceCertificate83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceCertificate83 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceCertificate83 = "REVIEW"
        Case Else
            CheckReinsuranceCertificate83 = "OK"
    End Select
End Function

Public Function CheckReinsuranceCertificate9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceCertificate9 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceCertificate9 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceCertificate9 = "REVIEW"
        Case Else
            CheckReinsuranceCertificate9 = "OK"
    End Select
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCertificateNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo2 = ""
        Exit Function
    End If
    FormatCertificateNo2 = Trim$(CStr(v))
End Function

Private Function LoadReinsuranceCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadReinsuranceCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceCertificate3", Err.Number, Err.Description
    LoadReinsuranceCertificate3 = False
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Private Function LoadReinsuranceCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadReinsuranceCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceCertificate4", Err.Number, Err.Description
    LoadReinsuranceCertificate4 = False
End Function

Public Function CheckReinsuranceCertificate3(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceCertificate3 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceCertificate3 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceCertificate3 = "REVIEW"
        Case Else
            CheckReinsuranceCertificate3 = "OK"
    End Select
End Function

Public Function CheckReinsuranceCertificate832(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceCertificate832 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceCertificate832 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceCertificate832 = "REVIEW"
        Case Else
            CheckReinsuranceCertificate832 = "OK"
    End Select
End Function

Private Function LoadReinsuranceCertificate5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceCertificate5 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadReinsuranceCertificate5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceCertificate5", Err.Number, Err.Description
    LoadReinsuranceCertificate5 = False
End Function

