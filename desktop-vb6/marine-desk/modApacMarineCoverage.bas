Attribute VB_Name = "modApacMarineCoverage"
Option Explicit

' Module modApacMarineCoverage - shared helpers for apac marine coverage

Private Const MAX_APAC_MARINE_COVERAGE As Long = 5000
Private m_CoverageNo As String
Private m_MarineRef As String
Private m_SettlementDate As String
Private m_InsuredName As String
Private m_PortOfDischarge As String
Private m_GrossWeightKg As String
Private m_SumInsured As String
Private m_PortOfLoading As String

Private Function LoadApacMarineCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadApacMarineCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineCoverage", Err.Number, Err.Description
    LoadApacMarineCoverage = False
End Function

Public Function CheckApacMarineCoverage72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineCoverage72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacMarineCoverage72 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineCoverage72 = "REVIEW"
        Case Else
            CheckApacMarineCoverage72 = "OK"
    End Select
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Private Function LoadApacMarineCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_MARINE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacMarineCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadApacMarineCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacMarineCoverage2", Err.Number, Err.Description
    LoadApacMarineCoverage2 = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckApacMarineCoverage37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacMarineCoverage37 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacMarineCoverage37 = "REFER"
        Case cAmount > cLimit
            CheckApacMarineCoverage37 = "REVIEW"
        Case Else
            CheckApacMarineCoverage37 = "OK"
    End Select
End Function

Public Function FormatGrossWeightKg2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg2 = ""
        Exit Function
    End If
    FormatGrossWeightKg2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

