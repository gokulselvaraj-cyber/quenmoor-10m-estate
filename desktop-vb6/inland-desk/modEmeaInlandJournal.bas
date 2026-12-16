Attribute VB_Name = "modEmeaInlandJournal"
Option Explicit

' Module modEmeaInlandJournal - shared helpers for emea inland journal

Private Const MAX_EMEA_INLAND_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_InlandRef As String
Private m_Priority As String
Private m_CurrencyCode As String
Private m_ContainerCount As String
Private m_BrokerRef As String
Private m_LineCount As String
Private m_PortOfLoading As String

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadEmeaInlandJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadEmeaInlandJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandJournal", Err.Number, Err.Description
    LoadEmeaInlandJournal = False
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatCurrencyCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode2 = ""
        Exit Function
    End If
    FormatCurrencyCode2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaInlandJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadEmeaInlandJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandJournal2", Err.Number, Err.Description
    LoadEmeaInlandJournal2 = False
End Function

Public Function FormatContainerCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount2 = ""
        Exit Function
    End If
    FormatContainerCount2 = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandJournal81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandJournal81 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandJournal81 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandJournal81 = "REVIEW"
        Case Else
            CheckEmeaInlandJournal81 = "OK"
    End Select
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaInlandJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadEmeaInlandJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandJournal3", Err.Number, Err.Description
    LoadEmeaInlandJournal3 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandJournal52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandJournal52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaInlandJournal52 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandJournal52 = "REVIEW"
        Case Else
            CheckEmeaInlandJournal52 = "OK"
    End Select
End Function

Public Function CheckEmeaInlandJournal13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandJournal13 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaInlandJournal13 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandJournal13 = "REVIEW"
        Case Else
            CheckEmeaInlandJournal13 = "OK"
    End Select
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

