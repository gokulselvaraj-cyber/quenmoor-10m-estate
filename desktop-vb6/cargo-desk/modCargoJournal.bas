Attribute VB_Name = "modCargoJournal"
Option Explicit

' Module modCargoJournal - shared helpers for cargo journal

Private Const MAX_CARGO_JOURNAL As Long = 500
Private m_JournalNo As String
Private m_CargoRef As String
Private m_VesselName As String
Private m_TreatyRef As String
Private m_CancelledFlag As String
Private m_CargoClass As String
Private m_InsuredName As String
Private m_NetAmount As String

Private Function LoadCargoJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadCargoJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoJournal", Err.Number, Err.Description
    LoadCargoJournal = False
End Function

Private Function LoadCargoJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadCargoJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoJournal2", Err.Number, Err.Description
    LoadCargoJournal2 = False
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckCargoJournal24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckCargoJournal24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoJournal24 = "REFER"
        Case cAmount > cLimit
            CheckCargoJournal24 = "REVIEW"
        Case Else
            CheckCargoJournal24 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

