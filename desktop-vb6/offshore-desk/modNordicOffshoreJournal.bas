Attribute VB_Name = "modNordicOffshoreJournal"
Option Explicit

' Module modNordicOffshoreJournal - shared helpers for nordic offshore journal

Private Const MAX_NORDIC_OFFSHORE_JOUR As Long = 5000
Private m_JournalNo As String
Private m_OffshoreRef As String
Private m_PerilCode As String
Private m_ContactEmail As String
Private m_TreatyRef As String
Private m_BrokerRef As String
Private m_LienFlag As String
Private m_RatePct As String

Private Function LoadNordicOffshoreJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicOffshoreJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreJournal", Err.Number, Err.Description
    LoadNordicOffshoreJournal = False
End Function

Private Function LoadNordicOffshoreJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicOffshoreJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreJournal2", Err.Number, Err.Description
    LoadNordicOffshoreJournal2 = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadNordicOffshoreJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicOffshoreJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreJournal3", Err.Number, Err.Description
    LoadNordicOffshoreJournal3 = False
End Function

Public Function FormatStatusCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode2 = ""
        Exit Function
    End If
    FormatStatusCode2 = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckNordicOffshoreJournal36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreJournal36 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicOffshoreJournal36 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreJournal36 = "REVIEW"
        Case Else
            CheckNordicOffshoreJournal36 = "OK"
    End Select
End Function

Public Function CheckNordicOffshoreJournal85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreJournal85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreJournal85 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreJournal85 = "REVIEW"
        Case Else
            CheckNordicOffshoreJournal85 = "OK"
    End Select
End Function

Public Function CheckNordicOffshoreJournal22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreJournal22 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreJournal22 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreJournal22 = "REVIEW"
        Case Else
            CheckNordicOffshoreJournal22 = "OK"
    End Select
End Function

Public Function CheckNordicOffshoreJournal2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreJournal2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicOffshoreJournal2 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreJournal2 = "REVIEW"
        Case Else
            CheckNordicOffshoreJournal2 = "OK"
    End Select
End Function

