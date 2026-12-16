Attribute VB_Name = "modEmeaLiabilityCoverage"
Option Explicit

' Module modEmeaLiabilityCoverage - shared helpers for emea liability coverage

Private Const MAX_EMEA_LIABILITY_COVER As Long = 20000
Private m_CoverageNo As String
Private m_LiabilityRef As String
Private m_DeductibleAmount As String
Private m_ContactEmail As String
Private m_ApprovedFlag As String
Private m_NetAmount As String
Private m_CreatedTs As String
Private m_VesselName As String

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaLiabilityCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaLiabilityCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityCoverage", Err.Number, Err.Description
    LoadEmeaLiabilityCoverage = False
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Private Function LoadEmeaLiabilityCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaLiabilityCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityCoverage2", Err.Number, Err.Description
    LoadEmeaLiabilityCoverage2 = False
End Function

Private Function LoadEmeaLiabilityCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaLiabilityCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityCoverage3", Err.Number, Err.Description
    LoadEmeaLiabilityCoverage3 = False
End Function

Private Function LoadEmeaLiabilityCoverage4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityCoverage4 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaLiabilityCoverage4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityCoverage4", Err.Number, Err.Description
    LoadEmeaLiabilityCoverage4 = False
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilityCoverage12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityCoverage12 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaLiabilityCoverage12 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityCoverage12 = "REVIEW"
        Case Else
            CheckEmeaLiabilityCoverage12 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityCoverage10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityCoverage10 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaLiabilityCoverage10 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityCoverage10 = "REVIEW"
        Case Else
            CheckEmeaLiabilityCoverage10 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityCoverage5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityCoverage5 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadEmeaLiabilityCoverage5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityCoverage5", Err.Number, Err.Description
    LoadEmeaLiabilityCoverage5 = False
End Function

