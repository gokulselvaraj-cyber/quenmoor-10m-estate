Attribute VB_Name = "modApacProjectJournal"
Option Explicit

' Module modApacProjectJournal - shared helpers for apac project journal

Private Const MAX_APAC_PROJECT_JOURNAL As Long = 20000
Private m_JournalNo As String
Private m_ProjectRef As String
Private m_TaxAmount As String
Private m_RatePct As String
Private m_GrossWeightKg As String
Private m_StatusCode As String
Private m_DeductibleAmount As String
Private m_ApprovedFlag As String

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Private Function LoadApacProjectJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadApacProjectJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectJournal", Err.Number, Err.Description
    LoadApacProjectJournal = False
End Function

Public Function FormatJournalNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo2 = ""
        Exit Function
    End If
    FormatJournalNo2 = Trim$(CStr(v))
End Function

Private Function LoadApacProjectJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadApacProjectJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectJournal2", Err.Number, Err.Description
    LoadApacProjectJournal2 = False
End Function

Public Function CheckApacProjectJournal37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectJournal37 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacProjectJournal37 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectJournal37 = "REVIEW"
        Case Else
            CheckApacProjectJournal37 = "OK"
    End Select
End Function

Private Function LoadApacProjectJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadApacProjectJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectJournal3", Err.Number, Err.Description
    LoadApacProjectJournal3 = False
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacProjectJournal14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectJournal14 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectJournal14 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectJournal14 = "REVIEW"
        Case Else
            CheckApacProjectJournal14 = "OK"
    End Select
End Function

Public Function CheckApacProjectJournal142(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectJournal142 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacProjectJournal142 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectJournal142 = "REVIEW"
        Case Else
            CheckApacProjectJournal142 = "OK"
    End Select
End Function

Private Function LoadApacProjectJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadApacProjectJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectJournal4", Err.Number, Err.Description
    LoadApacProjectJournal4 = False
End Function

