Attribute VB_Name = "modIberiaFleetCoverage"
Option Explicit

' Module modIberiaFleetCoverage - shared helpers for iberia fleet coverage

Private Const MAX_IBERIA_FLEET_COVERAG As Long = 5000
Private m_CoverageNo As String
Private m_FleetRef As String
Private m_VoyageRef As String
Private m_ContactEmail As String
Private m_PortOfLoading As String
Private m_RatePct As String
Private m_SumInsured As String
Private m_InsuredName As String

Public Function CheckIberiaFleetCoverage22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetCoverage22 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaFleetCoverage22 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetCoverage22 = "REVIEW"
        Case Else
            CheckIberiaFleetCoverage22 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadIberiaFleetCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaFleetCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetCoverage", Err.Number, Err.Description
    LoadIberiaFleetCoverage = False
End Function

Private Function LoadIberiaFleetCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaFleetCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetCoverage2", Err.Number, Err.Description
    LoadIberiaFleetCoverage2 = False
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Private Function LoadIberiaFleetCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaFleetCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetCoverage3", Err.Number, Err.Description
    LoadIberiaFleetCoverage3 = False
End Function

Public Function CheckIberiaFleetCoverage96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetCoverage96 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaFleetCoverage96 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetCoverage96 = "REVIEW"
        Case Else
            CheckIberiaFleetCoverage96 = "OK"
    End Select
End Function

Public Function CheckIberiaFleetCoverage28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetCoverage28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaFleetCoverage28 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetCoverage28 = "REVIEW"
        Case Else
            CheckIberiaFleetCoverage28 = "OK"
    End Select
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaFleetCoverage4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetCoverage4 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaFleetCoverage4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetCoverage4", Err.Number, Err.Description
    LoadIberiaFleetCoverage4 = False
End Function

Private Function LoadIberiaFleetCoverage5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetCoverage5 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaFleetCoverage5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetCoverage5", Err.Number, Err.Description
    LoadIberiaFleetCoverage5 = False
End Function

