Attribute VB_Name = "modNordicMarineJournal"
Option Explicit

' Module modNordicMarineJournal - shared helpers for nordic marine journal

Private Const MAX_NORDIC_MARINE_JOURNA As Long = 1000
Private m_JournalNo As String
Private m_MarineRef As String
Private m_PortOfLoading As String
Private m_InsuredName As String
Private m_GrossAmount As String
Private m_LineCount As String
Private m_RatePct As String
Private m_EffectiveDate As String

Public Function CheckNordicMarineJournal30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicMarineJournal30 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicMarineJournal30 = "REFER"
        Case cAmount > cLimit
            CheckNordicMarineJournal30 = "REVIEW"
        Case Else
            CheckNordicMarineJournal30 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicMarineJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadNordicMarineJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineJournal", Err.Number, Err.Description
    LoadNordicMarineJournal = False
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Private Function LoadNordicMarineJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadNordicMarineJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineJournal2", Err.Number, Err.Description
    LoadNordicMarineJournal2 = False
End Function

Private Function LoadNordicMarineJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadNordicMarineJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineJournal3", Err.Number, Err.Description
    LoadNordicMarineJournal3 = False
End Function

Public Function FormatMarineRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef2 = ""
        Exit Function
    End If
    FormatMarineRef2 = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function FormatMarineRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef3 = ""
        Exit Function
    End If
    FormatMarineRef3 = Trim$(CStr(v))
End Function

Private Function LoadNordicMarineJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_MARINE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicMarineJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadNordicMarineJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicMarineJournal4", Err.Number, Err.Description
    LoadNordicMarineJournal4 = False
End Function

