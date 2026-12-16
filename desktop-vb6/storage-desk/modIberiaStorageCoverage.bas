Attribute VB_Name = "modIberiaStorageCoverage"
Option Explicit

' Module modIberiaStorageCoverage - shared helpers for iberia storage coverage

Private Const MAX_IBERIA_STORAGE_COVER As Long = 20000
Private m_CoverageNo As String
Private m_StorageRef As String
Private m_ContactEmail As String
Private m_Priority As String
Private m_CreatedBy As String
Private m_VesselName As String
Private m_EffectiveDate As String
Private m_VoyageRef As String

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaStorageCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaStorageCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageCoverage", Err.Number, Err.Description
    LoadIberiaStorageCoverage = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaStorageCoverage8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageCoverage8 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageCoverage8 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageCoverage8 = "REVIEW"
        Case Else
            CheckIberiaStorageCoverage8 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageCoverage75(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageCoverage75 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageCoverage75 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageCoverage75 = "REVIEW"
        Case Else
            CheckIberiaStorageCoverage75 = "OK"
    End Select
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Private Function LoadIberiaStorageCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaStorageCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageCoverage2", Err.Number, Err.Description
    LoadIberiaStorageCoverage2 = False
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaStorageCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaStorageCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageCoverage3", Err.Number, Err.Description
    LoadIberiaStorageCoverage3 = False
End Function

Public Function CheckIberiaStorageCoverage52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageCoverage52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaStorageCoverage52 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageCoverage52 = "REVIEW"
        Case Else
            CheckIberiaStorageCoverage52 = "OK"
    End Select
End Function

Public Function FormatCoverageNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo2 = ""
        Exit Function
    End If
    FormatCoverageNo2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaStorageCoverage4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageCoverage4 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadIberiaStorageCoverage4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageCoverage4", Err.Number, Err.Description
    LoadIberiaStorageCoverage4 = False
End Function

