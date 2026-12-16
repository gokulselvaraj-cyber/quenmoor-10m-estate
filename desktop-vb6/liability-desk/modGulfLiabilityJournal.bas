Attribute VB_Name = "modGulfLiabilityJournal"
Option Explicit

' Module modGulfLiabilityJournal - shared helpers for gulf liability journal

Private Const MAX_GULF_LIABILITY_JOURN As Long = 500
Private m_JournalNo As String
Private m_LiabilityRef As String
Private m_CurrencyCode As String
Private m_VesselName As String
Private m_CreatedTs As String
Private m_PortOfDischarge As String
Private m_CountryCode As String
Private m_PerilCode As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Public Function CheckGulfLiabilityJournal6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfLiabilityJournal6 = "INVALID"
        Case cAmount > cLimit * 5
            CheckGulfLiabilityJournal6 = "REFER"
        Case cAmount > cLimit
            CheckGulfLiabilityJournal6 = "REVIEW"
        Case Else
            CheckGulfLiabilityJournal6 = "OK"
    End Select
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function CheckGulfLiabilityJournal24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckGulfLiabilityJournal24 = "INVALID"
        Case cAmount > cLimit * 5
            CheckGulfLiabilityJournal24 = "REFER"
        Case cAmount > cLimit
            CheckGulfLiabilityJournal24 = "REVIEW"
        Case Else
            CheckGulfLiabilityJournal24 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadGulfLiabilityJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_LIABILITY_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfLiabilityJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadGulfLiabilityJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfLiabilityJournal", Err.Number, Err.Description
    LoadGulfLiabilityJournal = False
End Function

Public Function FormatLiabilityRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef2 = ""
        Exit Function
    End If
    FormatLiabilityRef2 = Trim$(CStr(v))
End Function

Private Function LoadGulfLiabilityJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_LIABILITY_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfLiabilityJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadGulfLiabilityJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfLiabilityJournal2", Err.Number, Err.Description
    LoadGulfLiabilityJournal2 = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatVesselName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName2 = ""
        Exit Function
    End If
    FormatVesselName2 = Trim$(CStr(v))
End Function

Public Function CheckGulfLiabilityJournal63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfLiabilityJournal63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckGulfLiabilityJournal63 = "REFER"
        Case cAmount > cLimit
            CheckGulfLiabilityJournal63 = "REVIEW"
        Case Else
            CheckGulfLiabilityJournal63 = "OK"
    End Select
End Function

Private Function LoadGulfLiabilityJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_LIABILITY_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfLiabilityJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadGulfLiabilityJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfLiabilityJournal3", Err.Number, Err.Description
    LoadGulfLiabilityJournal3 = False
End Function

