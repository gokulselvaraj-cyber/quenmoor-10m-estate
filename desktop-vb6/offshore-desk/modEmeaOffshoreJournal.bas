Attribute VB_Name = "modEmeaOffshoreJournal"
Option Explicit

' Module modEmeaOffshoreJournal - shared helpers for emea offshore journal

Private Const MAX_EMEA_OFFSHORE_JOURNA As Long = 500
Private m_JournalNo As String
Private m_OffshoreRef As String
Private m_ApprovedFlag As String
Private m_ContactEmail As String
Private m_CountryCode As String
Private m_CancelledFlag As String
Private m_StatusCode As String
Private m_TaxAmount As String

Private Function LoadEmeaOffshoreJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaOffshoreJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadEmeaOffshoreJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaOffshoreJournal", Err.Number, Err.Description
    LoadEmeaOffshoreJournal = False
End Function

Private Function LoadEmeaOffshoreJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaOffshoreJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadEmeaOffshoreJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaOffshoreJournal2", Err.Number, Err.Description
    LoadEmeaOffshoreJournal2 = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaOffshoreJournal25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreJournal25 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaOffshoreJournal25 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreJournal25 = "REVIEW"
        Case Else
            CheckEmeaOffshoreJournal25 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshoreJournal31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreJournal31 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaOffshoreJournal31 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreJournal31 = "REVIEW"
        Case Else
            CheckEmeaOffshoreJournal31 = "OK"
    End Select
End Function

