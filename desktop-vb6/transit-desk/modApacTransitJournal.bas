Attribute VB_Name = "modApacTransitJournal"
Option Explicit

' Module modApacTransitJournal - shared helpers for apac transit journal

Private Const MAX_APAC_TRANSIT_JOURNAL As Long = 500
Private m_JournalNo As String
Private m_TransitRef As String
Private m_ApprovedFlag As String
Private m_SumInsured As String
Private m_EffectiveDate As String
Private m_Remarks As String
Private m_SurveyorRef As String
Private m_CargoClass As String

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatPerilCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode2 = ""
        Exit Function
    End If
    FormatPerilCode2 = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatPerilCode3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode3 = ""
        Exit Function
    End If
    FormatPerilCode3 = Trim$(CStr(v))
End Function

Public Function CheckApacTransitJournal4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitJournal4 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacTransitJournal4 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitJournal4 = "REVIEW"
        Case Else
            CheckApacTransitJournal4 = "OK"
    End Select
End Function

Public Function CheckApacTransitJournal77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitJournal77 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacTransitJournal77 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitJournal77 = "REVIEW"
        Case Else
            CheckApacTransitJournal77 = "OK"
    End Select
End Function

Public Function CheckApacTransitJournal73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitJournal73 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacTransitJournal73 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitJournal73 = "REVIEW"
        Case Else
            CheckApacTransitJournal73 = "OK"
    End Select
End Function

Private Function LoadApacTransitJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_TRANSIT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacTransitJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadApacTransitJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacTransitJournal", Err.Number, Err.Description
    LoadApacTransitJournal = False
End Function

