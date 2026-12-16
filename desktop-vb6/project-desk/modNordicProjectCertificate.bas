Attribute VB_Name = "modNordicProjectCertificate"
Option Explicit

' Module modNordicProjectCertificate - shared helpers for nordic project certificate

Private Const MAX_NORDIC_PROJECT_CERTI As Long = 1000
Private m_CertificateNo As String
Private m_ProjectRef As String
Private m_ApprovedFlag As String
Private m_UpdatedTs As String
Private m_SettlementDate As String
Private m_GrossAmount As String
Private m_EffectiveDate As String
Private m_SumInsured As String

Public Function CheckNordicProjectCertificate37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectCertificate37 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicProjectCertificate37 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectCertificate37 = "REVIEW"
        Case Else
            CheckNordicProjectCertificate37 = "OK"
    End Select
End Function

Public Function CheckNordicProjectCertificate2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectCertificate2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectCertificate2 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectCertificate2 = "REVIEW"
        Case Else
            CheckNordicProjectCertificate2 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicProjectCertificate(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectCertificate = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicProjectCertificate = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectCertificate", Err.Number, Err.Description
    LoadNordicProjectCertificate = False
End Function

Public Function CheckNordicProjectCertificate29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectCertificate29 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectCertificate29 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectCertificate29 = "REVIEW"
        Case Else
            CheckNordicProjectCertificate29 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicProjectCertificate3(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectCertificate3 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicProjectCertificate3 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectCertificate3 = "REVIEW"
        Case Else
            CheckNordicProjectCertificate3 = "OK"
    End Select
End Function

Private Function LoadNordicProjectCertificate2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectCertificate2 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicProjectCertificate2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectCertificate2", Err.Number, Err.Description
    LoadNordicProjectCertificate2 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicProjectCertificate8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectCertificate8 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectCertificate8 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectCertificate8 = "REVIEW"
        Case Else
            CheckNordicProjectCertificate8 = "OK"
    End Select
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatApprovedFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag2 = ""
        Exit Function
    End If
    FormatApprovedFlag2 = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectCertificate3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectCertificate3 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicProjectCertificate3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectCertificate3", Err.Number, Err.Description
    LoadNordicProjectCertificate3 = False
End Function

Public Function FormatUpdatedTs3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs3 = ""
        Exit Function
    End If
    FormatUpdatedTs3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatApprovedFlag3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag3 = ""
        Exit Function
    End If
    FormatApprovedFlag3 = Trim$(CStr(v))
End Function

Public Function FormatCertificateNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCertificateNo = ""
        Exit Function
    End If
    FormatCertificateNo = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectCertificate4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_CERTIFICATE WHERE CERTIFICATE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectCertificate4 = False
    Else
        m_CertificateNo = rs.Fields("CERTIFICATE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicProjectCertificate4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectCertificate4", Err.Number, Err.Description
    LoadNordicProjectCertificate4 = False
End Function

