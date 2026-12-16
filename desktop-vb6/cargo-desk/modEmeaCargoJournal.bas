Attribute VB_Name = "modEmeaCargoJournal"
Option Explicit

' Module modEmeaCargoJournal - shared helpers for emea cargo journal

Private Const MAX_EMEA_CARGO_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_CargoRef As String
Private m_ReserveAmount As String
Private m_Priority As String
Private m_LienFlag As String
Private m_ExpiryDate As String
Private m_ApprovedFlag As String
Private m_StatusCode As String

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaCargoJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadEmeaCargoJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoJournal", Err.Number, Err.Description
    LoadEmeaCargoJournal = False
End Function

Public Function CheckEmeaCargoJournal24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoJournal24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaCargoJournal24 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoJournal24 = "REVIEW"
        Case Else
            CheckEmeaCargoJournal24 = "OK"
    End Select
End Function

Private Function LoadEmeaCargoJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadEmeaCargoJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoJournal2", Err.Number, Err.Description
    LoadEmeaCargoJournal2 = False
End Function

Public Function CheckEmeaCargoJournal16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoJournal16 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaCargoJournal16 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoJournal16 = "REVIEW"
        Case Else
            CheckEmeaCargoJournal16 = "OK"
    End Select
End Function

