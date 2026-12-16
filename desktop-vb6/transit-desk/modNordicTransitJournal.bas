Attribute VB_Name = "modNordicTransitJournal"
Option Explicit

' Module modNordicTransitJournal - shared helpers for nordic transit journal

Private Const MAX_NORDIC_TRANSIT_JOURN As Long = 20000
Private m_JournalNo As String
Private m_TransitRef As String
Private m_CargoClass As String
Private m_GrossAmount As String
Private m_ApprovedFlag As String
Private m_SurveyorRef As String
Private m_RatePct As String
Private m_ReserveAmount As String

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Private Function LoadNordicTransitJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicTransitJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitJournal", Err.Number, Err.Description
    LoadNordicTransitJournal = False
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitJournal61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitJournal61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitJournal61 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitJournal61 = "REVIEW"
        Case Else
            CheckNordicTransitJournal61 = "OK"
    End Select
End Function

Public Function CheckNordicTransitJournal55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitJournal55 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitJournal55 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitJournal55 = "REVIEW"
        Case Else
            CheckNordicTransitJournal55 = "OK"
    End Select
End Function

Private Function LoadNordicTransitJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicTransitJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitJournal2", Err.Number, Err.Description
    LoadNordicTransitJournal2 = False
End Function

Private Function LoadNordicTransitJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadNordicTransitJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitJournal3", Err.Number, Err.Description
    LoadNordicTransitJournal3 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function FormatJournalNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo2 = ""
        Exit Function
    End If
    FormatJournalNo2 = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitJournal76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitJournal76 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitJournal76 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitJournal76 = "REVIEW"
        Case Else
            CheckNordicTransitJournal76 = "OK"
    End Select
End Function

