Attribute VB_Name = "modAmerHullCoverage"
Option Explicit

' Module modAmerHullCoverage - shared helpers for amer hull coverage

Private Const MAX_AMER_HULL_COVERAGE As Long = 1000
Private m_CoverageNo As String
Private m_HullRef As String
Private m_Remarks As String
Private m_CreatedBy As String
Private m_CreatedTs As String
Private m_GrossWeightKg As String
Private m_TaxAmount As String
Private m_TreatyRef As String

Public Function CheckAmerHullCoverage99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullCoverage99 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerHullCoverage99 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullCoverage99 = "REVIEW"
        Case Else
            CheckAmerHullCoverage99 = "OK"
    End Select
End Function

Private Function LoadAmerHullCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadAmerHullCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullCoverage", Err.Number, Err.Description
    LoadAmerHullCoverage = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Private Function LoadAmerHullCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadAmerHullCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullCoverage2", Err.Number, Err.Description
    LoadAmerHullCoverage2 = False
End Function

Public Function CheckAmerHullCoverage83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullCoverage83 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerHullCoverage83 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullCoverage83 = "REVIEW"
        Case Else
            CheckAmerHullCoverage83 = "OK"
    End Select
End Function

