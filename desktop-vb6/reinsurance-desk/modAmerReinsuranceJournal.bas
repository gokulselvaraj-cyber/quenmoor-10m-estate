Attribute VB_Name = "modAmerReinsuranceJournal"
Option Explicit

' Module modAmerReinsuranceJournal - shared helpers for amer reinsurance journal

Private Const MAX_AMER_REINSURANCE_JOU As Long = 20000
Private m_JournalNo As String
Private m_ReinsuranceRef As String
Private m_InsuredName As String
Private m_ContainerCount As String
Private m_UpdatedTs As String
Private m_SurveyorRef As String
Private m_LineCount As String
Private m_CreatedTs As String

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckAmerReinsuranceJournal18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceJournal18 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceJournal18 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceJournal18 = "REVIEW"
        Case Else
            CheckAmerReinsuranceJournal18 = "OK"
    End Select
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckAmerReinsuranceJournal73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceJournal73 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerReinsuranceJournal73 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceJournal73 = "REVIEW"
        Case Else
            CheckAmerReinsuranceJournal73 = "OK"
    End Select
End Function

Public Function FormatContainerCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount2 = ""
        Exit Function
    End If
    FormatContainerCount2 = Trim$(CStr(v))
End Function

Private Function LoadAmerReinsuranceJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerReinsuranceJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerReinsuranceJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerReinsuranceJournal", Err.Number, Err.Description
    LoadAmerReinsuranceJournal = False
End Function

Public Function FormatContainerCount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount3 = ""
        Exit Function
    End If
    FormatContainerCount3 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function CheckAmerReinsuranceJournal49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerReinsuranceJournal49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerReinsuranceJournal49 = "REFER"
        Case cAmount > cLimit
            CheckAmerReinsuranceJournal49 = "REVIEW"
        Case Else
            CheckAmerReinsuranceJournal49 = "OK"
    End Select
End Function

