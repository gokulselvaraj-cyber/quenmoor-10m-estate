Attribute VB_Name = "modIberiaReinsuranceJournal"
Option Explicit

' Module modIberiaReinsuranceJournal - shared helpers for iberia reinsurance journal

Private Const MAX_IBERIA_REINSURANCE_J As Long = 5000
Private m_JournalNo As String
Private m_ReinsuranceRef As String
Private m_GrossWeightKg As String
Private m_CargoClass As String
Private m_SumInsured As String
Private m_ContactEmail As String
Private m_RatePct As String
Private m_GrossAmount As String

Public Function CheckIberiaReinsuranceJournal56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceJournal56 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsuranceJournal56 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceJournal56 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceJournal56 = "OK"
    End Select
End Function

Private Function LoadIberiaReinsuranceJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaReinsuranceJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceJournal", Err.Number, Err.Description
    LoadIberiaReinsuranceJournal = False
End Function

Public Function CheckIberiaReinsuranceJournal85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceJournal85 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaReinsuranceJournal85 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceJournal85 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceJournal85 = "OK"
    End Select
End Function

Private Function LoadIberiaReinsuranceJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaReinsuranceJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceJournal2", Err.Number, Err.Description
    LoadIberiaReinsuranceJournal2 = False
End Function

Private Function LoadIberiaReinsuranceJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaReinsuranceJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaReinsuranceJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaReinsuranceJournal3", Err.Number, Err.Description
    LoadIberiaReinsuranceJournal3 = False
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaReinsuranceJournal18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceJournal18 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaReinsuranceJournal18 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceJournal18 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceJournal18 = "OK"
    End Select
End Function

Public Function CheckIberiaReinsuranceJournal61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaReinsuranceJournal61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaReinsuranceJournal61 = "REFER"
        Case cAmount > cLimit
            CheckIberiaReinsuranceJournal61 = "REVIEW"
        Case Else
            CheckIberiaReinsuranceJournal61 = "OK"
    End Select
End Function

