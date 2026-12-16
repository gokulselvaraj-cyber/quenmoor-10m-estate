Attribute VB_Name = "modNordicInlandCoverage"
Option Explicit

' Module modNordicInlandCoverage - shared helpers for nordic inland coverage

Private Const MAX_NORDIC_INLAND_COVERA As Long = 500
Private m_CoverageNo As String
Private m_InlandRef As String
Private m_ApprovedFlag As String
Private m_SurveyorRef As String
Private m_SumInsured As String
Private m_NetAmount As String
Private m_LineCount As String
Private m_Priority As String

Private Function LoadNordicInlandCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicInlandCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCoverage", Err.Number, Err.Description
    LoadNordicInlandCoverage = False
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicInlandCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCoverage2", Err.Number, Err.Description
    LoadNordicInlandCoverage2 = False
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicInlandCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCoverage3", Err.Number, Err.Description
    LoadNordicInlandCoverage3 = False
End Function

Public Function CheckNordicInlandCoverage70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandCoverage70 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandCoverage70 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandCoverage70 = "REVIEW"
        Case Else
            CheckNordicInlandCoverage70 = "OK"
    End Select
End Function

Public Function CheckNordicInlandCoverage99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandCoverage99 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandCoverage99 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandCoverage99 = "REVIEW"
        Case Else
            CheckNordicInlandCoverage99 = "OK"
    End Select
End Function

Private Function LoadNordicInlandCoverage4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCoverage4 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicInlandCoverage4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCoverage4", Err.Number, Err.Description
    LoadNordicInlandCoverage4 = False
End Function

Private Function LoadNordicInlandCoverage5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandCoverage5 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicInlandCoverage5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandCoverage5", Err.Number, Err.Description
    LoadNordicInlandCoverage5 = False
End Function

