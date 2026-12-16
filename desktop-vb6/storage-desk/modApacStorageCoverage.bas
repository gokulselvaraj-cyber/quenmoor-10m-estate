Attribute VB_Name = "modApacStorageCoverage"
Option Explicit

' Module modApacStorageCoverage - shared helpers for apac storage coverage

Private Const MAX_APAC_STORAGE_COVERAG As Long = 20000
Private m_CoverageNo As String
Private m_StorageRef As String
Private m_TreatyRef As String
Private m_LienFlag As String
Private m_VesselName As String
Private m_CreatedTs As String
Private m_CreatedBy As String
Private m_Priority As String

Public Function CheckApacStorageCoverage47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageCoverage47 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageCoverage47 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageCoverage47 = "REVIEW"
        Case Else
            CheckApacStorageCoverage47 = "OK"
    End Select
End Function

Private Function LoadApacStorageCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacStorageCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageCoverage", Err.Number, Err.Description
    LoadApacStorageCoverage = False
End Function

Public Function CheckApacStorageCoverage16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageCoverage16 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacStorageCoverage16 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageCoverage16 = "REVIEW"
        Case Else
            CheckApacStorageCoverage16 = "OK"
    End Select
End Function

Private Function LoadApacStorageCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacStorageCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageCoverage2", Err.Number, Err.Description
    LoadApacStorageCoverage2 = False
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

