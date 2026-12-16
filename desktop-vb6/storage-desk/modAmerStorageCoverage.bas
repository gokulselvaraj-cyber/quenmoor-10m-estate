Attribute VB_Name = "modAmerStorageCoverage"
Option Explicit

' Module modAmerStorageCoverage - shared helpers for amer storage coverage

Private Const MAX_AMER_STORAGE_COVERAG As Long = 20000
Private m_CoverageNo As String
Private m_StorageRef As String
Private m_Quantity As String
Private m_ContactEmail As String
Private m_SurveyorRef As String
Private m_Remarks As String
Private m_RatePct As String
Private m_SettlementDate As String

Private Function LoadAmerStorageCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadAmerStorageCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageCoverage", Err.Number, Err.Description
    LoadAmerStorageCoverage = False
End Function

Public Function CheckAmerStorageCoverage56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageCoverage56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageCoverage56 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageCoverage56 = "REVIEW"
        Case Else
            CheckAmerStorageCoverage56 = "OK"
    End Select
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Private Function LoadAmerStorageCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadAmerStorageCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageCoverage2", Err.Number, Err.Description
    LoadAmerStorageCoverage2 = False
End Function

Private Function LoadAmerStorageCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadAmerStorageCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageCoverage3", Err.Number, Err.Description
    LoadAmerStorageCoverage3 = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckAmerStorageCoverage95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageCoverage95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStorageCoverage95 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageCoverage95 = "REVIEW"
        Case Else
            CheckAmerStorageCoverage95 = "OK"
    End Select
End Function

Public Function CheckAmerStorageCoverage50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageCoverage50 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStorageCoverage50 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageCoverage50 = "REVIEW"
        Case Else
            CheckAmerStorageCoverage50 = "OK"
    End Select
End Function

