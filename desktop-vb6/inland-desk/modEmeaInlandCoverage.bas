Attribute VB_Name = "modEmeaInlandCoverage"
Option Explicit

' Module modEmeaInlandCoverage - shared helpers for emea inland coverage

Private Const MAX_EMEA_INLAND_COVERAGE As Long = 1000
Private m_CoverageNo As String
Private m_InlandRef As String
Private m_CountryCode As String
Private m_TaxAmount As String
Private m_PortOfDischarge As String
Private m_GrossWeightKg As String
Private m_SurveyorRef As String
Private m_TreatyRef As String

Private Function LoadEmeaInlandCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadEmeaInlandCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandCoverage", Err.Number, Err.Description
    LoadEmeaInlandCoverage = False
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandCoverage65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandCoverage65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandCoverage65 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandCoverage65 = "REVIEW"
        Case Else
            CheckEmeaInlandCoverage65 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadEmeaInlandCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandCoverage2", Err.Number, Err.Description
    LoadEmeaInlandCoverage2 = False
End Function

Public Function CheckEmeaInlandCoverage67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandCoverage67 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandCoverage67 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandCoverage67 = "REVIEW"
        Case Else
            CheckEmeaInlandCoverage67 = "OK"
    End Select
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaInlandCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadEmeaInlandCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandCoverage3", Err.Number, Err.Description
    LoadEmeaInlandCoverage3 = False
End Function

