Attribute VB_Name = "modAmerMarineJournal"
Option Explicit

' Module modAmerMarineJournal - shared helpers for amer marine journal

Private Const MAX_AMER_MARINE_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_MarineRef As String
Private m_PortOfDischarge As String
Private m_CreatedTs As String
Private m_LienFlag As String
Private m_CountryCode As String
Private m_CargoClass As String
Private m_LineCount As String

Public Function CheckAmerMarineJournal37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineJournal37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineJournal37 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineJournal37 = "REVIEW"
        Case Else
            CheckAmerMarineJournal37 = "OK"
    End Select
End Function

Private Function LoadAmerMarineJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadAmerMarineJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineJournal", Err.Number, Err.Description
    LoadAmerMarineJournal = False
End Function

Private Function LoadAmerMarineJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadAmerMarineJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineJournal2", Err.Number, Err.Description
    LoadAmerMarineJournal2 = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckAmerMarineJournal96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineJournal96 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineJournal96 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineJournal96 = "REVIEW"
        Case Else
            CheckAmerMarineJournal96 = "OK"
    End Select
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadAmerMarineJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadAmerMarineJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineJournal3", Err.Number, Err.Description
    LoadAmerMarineJournal3 = False
End Function

