Attribute VB_Name = "modAmerOffshoreJournal"
Option Explicit

' Module modAmerOffshoreJournal - shared helpers for amer offshore journal

Private Const MAX_AMER_OFFSHORE_JOURNA As Long = 1000
Private m_JournalNo As String
Private m_OffshoreRef As String
Private m_PortOfLoading As String
Private m_CountryCode As String
Private m_VoyageRef As String
Private m_GrossWeightKg As String
Private m_LineCount As String
Private m_InsuredName As String

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreJournal90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreJournal90 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreJournal90 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreJournal90 = "REVIEW"
        Case Else
            CheckAmerOffshoreJournal90 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReserveAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount2 = ""
        Exit Function
    End If
    FormatReserveAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef2 = ""
        Exit Function
    End If
    FormatOffshoreRef2 = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreJournal26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreJournal26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreJournal26 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreJournal26 = "REVIEW"
        Case Else
            CheckAmerOffshoreJournal26 = "OK"
    End Select
End Function

Private Function LoadAmerOffshoreJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadAmerOffshoreJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreJournal", Err.Number, Err.Description
    LoadAmerOffshoreJournal = False
End Function

Public Function CheckAmerOffshoreJournal19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreJournal19 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreJournal19 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreJournal19 = "REVIEW"
        Case Else
            CheckAmerOffshoreJournal19 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatJournalNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo2 = ""
        Exit Function
    End If
    FormatJournalNo2 = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Private Function LoadAmerOffshoreJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadAmerOffshoreJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreJournal2", Err.Number, Err.Description
    LoadAmerOffshoreJournal2 = False
End Function

Public Function CheckAmerOffshoreJournal69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreJournal69 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreJournal69 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreJournal69 = "REVIEW"
        Case Else
            CheckAmerOffshoreJournal69 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerOffshoreJournal60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreJournal60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreJournal60 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreJournal60 = "REVIEW"
        Case Else
            CheckAmerOffshoreJournal60 = "OK"
    End Select
End Function

Private Function LoadAmerOffshoreJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadAmerOffshoreJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreJournal3", Err.Number, Err.Description
    LoadAmerOffshoreJournal3 = False
End Function

