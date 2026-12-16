Attribute VB_Name = "modNordicHullJournal"
Option Explicit

' Module modNordicHullJournal - shared helpers for nordic hull journal

Private Const MAX_NORDIC_HULL_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_HullRef As String
Private m_CreatedBy As String
Private m_NetAmount As String
Private m_CargoClass As String
Private m_Quantity As String
Private m_TreatyRef As String
Private m_StatusCode As String

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function CheckNordicHullJournal66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullJournal66 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullJournal66 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullJournal66 = "REVIEW"
        Case Else
            CheckNordicHullJournal66 = "OK"
    End Select
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function FormatQuantity2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity2 = ""
        Exit Function
    End If
    FormatQuantity2 = Trim$(CStr(v))
End Function

Public Function FormatHullRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef2 = ""
        Exit Function
    End If
    FormatHullRef2 = Trim$(CStr(v))
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Private Function LoadNordicHullJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadNordicHullJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullJournal", Err.Number, Err.Description
    LoadNordicHullJournal = False
End Function

Public Function CheckNordicHullJournal37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullJournal37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicHullJournal37 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullJournal37 = "REVIEW"
        Case Else
            CheckNordicHullJournal37 = "OK"
    End Select
End Function

Private Function LoadNordicHullJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadNordicHullJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullJournal2", Err.Number, Err.Description
    LoadNordicHullJournal2 = False
End Function

Public Function CheckNordicHullJournal46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullJournal46 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullJournal46 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullJournal46 = "REVIEW"
        Case Else
            CheckNordicHullJournal46 = "OK"
    End Select
End Function

Public Function CheckNordicHullJournal42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullJournal42 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicHullJournal42 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullJournal42 = "REVIEW"
        Case Else
            CheckNordicHullJournal42 = "OK"
    End Select
End Function

