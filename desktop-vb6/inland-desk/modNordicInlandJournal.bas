Attribute VB_Name = "modNordicInlandJournal"
Option Explicit

' Module modNordicInlandJournal - shared helpers for nordic inland journal

Private Const MAX_NORDIC_INLAND_JOURNA As Long = 20000
Private m_JournalNo As String
Private m_InlandRef As String
Private m_PortOfDischarge As String
Private m_CargoClass As String
Private m_CountryCode As String
Private m_ReserveAmount As String
Private m_GrossWeightKg As String
Private m_LienFlag As String

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPortOfDischarge2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge2 = ""
        Exit Function
    End If
    FormatPortOfDischarge2 = Trim$(CStr(v))
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicInlandJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadNordicInlandJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandJournal", Err.Number, Err.Description
    LoadNordicInlandJournal = False
End Function

Public Function CheckNordicInlandJournal28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandJournal28 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandJournal28 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandJournal28 = "REVIEW"
        Case Else
            CheckNordicInlandJournal28 = "OK"
    End Select
End Function

Public Function CheckNordicInlandJournal26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandJournal26 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandJournal26 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandJournal26 = "REVIEW"
        Case Else
            CheckNordicInlandJournal26 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadNordicInlandJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandJournal2", Err.Number, Err.Description
    LoadNordicInlandJournal2 = False
End Function

Private Function LoadNordicInlandJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadNordicInlandJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandJournal3", Err.Number, Err.Description
    LoadNordicInlandJournal3 = False
End Function

Public Function FormatGrossWeightKg2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg2 = ""
        Exit Function
    End If
    FormatGrossWeightKg2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCurrencyCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode2 = ""
        Exit Function
    End If
    FormatCurrencyCode2 = Trim$(CStr(v))
End Function

Public Function CheckNordicInlandJournal95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandJournal95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandJournal95 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandJournal95 = "REVIEW"
        Case Else
            CheckNordicInlandJournal95 = "OK"
    End Select
End Function

Private Function LoadNordicInlandJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadNordicInlandJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandJournal4", Err.Number, Err.Description
    LoadNordicInlandJournal4 = False
End Function

