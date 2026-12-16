Attribute VB_Name = "modProjectJournal"
Option Explicit

' Module modProjectJournal - shared helpers for project journal

Private Const MAX_PROJECT_JOURNAL As Long = 500
Private m_JournalNo As String
Private m_ProjectRef As String
Private m_CreatedBy As String
Private m_NetAmount As String
Private m_Remarks As String
Private m_ExpiryDate As String
Private m_CargoClass As String
Private m_PortOfLoading As String

Public Function CheckProjectJournal40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckProjectJournal40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckProjectJournal40 = "REFER"
        Case cAmount > cLimit
            CheckProjectJournal40 = "REVIEW"
        Case Else
            CheckProjectJournal40 = "OK"
    End Select
End Function

Private Function LoadProjectJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal", Err.Number, Err.Description
    LoadProjectJournal = False
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Private Function LoadProjectJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal2", Err.Number, Err.Description
    LoadProjectJournal2 = False
End Function

Private Function LoadProjectJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal3", Err.Number, Err.Description
    LoadProjectJournal3 = False
End Function

Private Function LoadProjectJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal4", Err.Number, Err.Description
    LoadProjectJournal4 = False
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckProjectJournal34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckProjectJournal34 = "INVALID"
        Case cAmount > cLimit * 2
            CheckProjectJournal34 = "REFER"
        Case cAmount > cLimit
            CheckProjectJournal34 = "REVIEW"
        Case Else
            CheckProjectJournal34 = "OK"
    End Select
End Function

Private Function LoadProjectJournal5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal5 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal5", Err.Number, Err.Description
    LoadProjectJournal5 = False
End Function

Private Function LoadProjectJournal6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal6 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal6", Err.Number, Err.Description
    LoadProjectJournal6 = False
End Function

Private Function LoadProjectJournal7(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectJournal7 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadProjectJournal7 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectJournal7", Err.Number, Err.Description
    LoadProjectJournal7 = False
End Function

