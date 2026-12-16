Attribute VB_Name = "modEmeaCargoCoverage"
Option Explicit

' Module modEmeaCargoCoverage - shared helpers for emea cargo coverage

Private Const MAX_EMEA_CARGO_COVERAGE As Long = 1000
Private m_CoverageNo As String
Private m_CargoRef As String
Private m_GrossWeightKg As String
Private m_InsuredName As String
Private m_RatePct As String
Private m_UpdatedTs As String
Private m_CreatedTs As String
Private m_BrokerRef As String

Public Function CheckEmeaCargoCoverage4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoCoverage4 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaCargoCoverage4 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoCoverage4 = "REVIEW"
        Case Else
            CheckEmeaCargoCoverage4 = "OK"
    End Select
End Function

Private Function LoadEmeaCargoCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaCargoCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoCoverage", Err.Number, Err.Description
    LoadEmeaCargoCoverage = False
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function CheckEmeaCargoCoverage88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoCoverage88 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaCargoCoverage88 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoCoverage88 = "REVIEW"
        Case Else
            CheckEmeaCargoCoverage88 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaCargoCoverage39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoCoverage39 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaCargoCoverage39 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoCoverage39 = "REVIEW"
        Case Else
            CheckEmeaCargoCoverage39 = "OK"
    End Select
End Function

Private Function LoadEmeaCargoCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaCargoCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoCoverage2", Err.Number, Err.Description
    LoadEmeaCargoCoverage2 = False
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaCargoCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaCargoCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoCoverage3", Err.Number, Err.Description
    LoadEmeaCargoCoverage3 = False
End Function

