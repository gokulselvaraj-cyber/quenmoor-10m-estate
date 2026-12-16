Attribute VB_Name = "modHullJournal"
Option Explicit

' Module modHullJournal - shared helpers for hull journal

Private Const MAX_HULL_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_HullRef As String
Private m_TreatyRef As String
Private m_SumInsured As String
Private m_ReserveAmount As String
Private m_CreatedBy As String
Private m_BrokerRef As String
Private m_CargoClass As String

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckHullJournal56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullJournal56 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullJournal56 = "REFER"
        Case cAmount > cLimit
            CheckHullJournal56 = "REVIEW"
        Case Else
            CheckHullJournal56 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadHullJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadHullJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullJournal", Err.Number, Err.Description
    LoadHullJournal = False
End Function

Public Function CheckHullJournal18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckHullJournal18 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullJournal18 = "REFER"
        Case cAmount > cLimit
            CheckHullJournal18 = "REVIEW"
        Case Else
            CheckHullJournal18 = "OK"
    End Select
End Function

Private Function LoadHullJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadHullJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullJournal2", Err.Number, Err.Description
    LoadHullJournal2 = False
End Function

Private Function LoadHullJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadHullJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullJournal3", Err.Number, Err.Description
    LoadHullJournal3 = False
End Function

Private Function LoadHullJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadHullJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullJournal4", Err.Number, Err.Description
    LoadHullJournal4 = False
End Function

