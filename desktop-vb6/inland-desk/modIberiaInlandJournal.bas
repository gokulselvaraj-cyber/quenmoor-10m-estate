Attribute VB_Name = "modIberiaInlandJournal"
Option Explicit

' Module modIberiaInlandJournal - shared helpers for iberia inland journal

Private Const MAX_IBERIA_INLAND_JOURNA As Long = 500
Private m_JournalNo As String
Private m_InlandRef As String
Private m_DeductibleAmount As String
Private m_CurrencyCode As String
Private m_CargoClass As String
Private m_StatusCode As String
Private m_SettlementDate As String
Private m_PortOfLoading As String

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

Public Function CheckIberiaInlandJournal80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandJournal80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandJournal80 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandJournal80 = "REVIEW"
        Case Else
            CheckIberiaInlandJournal80 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandJournal73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandJournal73 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandJournal73 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandJournal73 = "REVIEW"
        Case Else
            CheckIberiaInlandJournal73 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaInlandJournal76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandJournal76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandJournal76 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandJournal76 = "REVIEW"
        Case Else
            CheckIberiaInlandJournal76 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandJournal62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandJournal62 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandJournal62 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandJournal62 = "REVIEW"
        Case Else
            CheckIberiaInlandJournal62 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaInlandJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadIberiaInlandJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandJournal", Err.Number, Err.Description
    LoadIberiaInlandJournal = False
End Function

