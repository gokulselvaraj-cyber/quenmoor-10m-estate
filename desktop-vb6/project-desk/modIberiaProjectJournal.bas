Attribute VB_Name = "modIberiaProjectJournal"
Option Explicit

' Module modIberiaProjectJournal - shared helpers for iberia project journal

Private Const MAX_IBERIA_PROJECT_JOURN As Long = 500
Private m_JournalNo As String
Private m_ProjectRef As String
Private m_InsuredName As String
Private m_NetAmount As String
Private m_Remarks As String
Private m_LineCount As String
Private m_ApprovedFlag As String
Private m_CancelledFlag As String

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckIberiaProjectJournal91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectJournal91 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectJournal91 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectJournal91 = "REVIEW"
        Case Else
            CheckIberiaProjectJournal91 = "OK"
    End Select
End Function

Private Function LoadIberiaProjectJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaProjectJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectJournal", Err.Number, Err.Description
    LoadIberiaProjectJournal = False
End Function

Public Function CheckIberiaProjectJournal10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectJournal10 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaProjectJournal10 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectJournal10 = "REVIEW"
        Case Else
            CheckIberiaProjectJournal10 = "OK"
    End Select
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatRemarks2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks2 = ""
        Exit Function
    End If
    FormatRemarks2 = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaProjectJournal98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectJournal98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectJournal98 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectJournal98 = "REVIEW"
        Case Else
            CheckIberiaProjectJournal98 = "OK"
    End Select
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaProjectJournal34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectJournal34 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectJournal34 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectJournal34 = "REVIEW"
        Case Else
            CheckIberiaProjectJournal34 = "OK"
    End Select
End Function

Private Function LoadIberiaProjectJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaProjectJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectJournal2", Err.Number, Err.Description
    LoadIberiaProjectJournal2 = False
End Function

Private Function LoadIberiaProjectJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaProjectJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectJournal3", Err.Number, Err.Description
    LoadIberiaProjectJournal3 = False
End Function

