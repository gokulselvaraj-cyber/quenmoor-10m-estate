Attribute VB_Name = "modNordicHullCoverage"
Option Explicit

' Module modNordicHullCoverage - shared helpers for nordic hull coverage

Private Const MAX_NORDIC_HULL_COVERAGE As Long = 500
Private m_CoverageNo As String
Private m_HullRef As String
Private m_ContainerCount As String
Private m_SettlementDate As String
Private m_EffectiveDate As String
Private m_ReserveAmount As String
Private m_SumInsured As String
Private m_RatePct As String

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckNordicHullCoverage88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullCoverage88 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicHullCoverage88 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullCoverage88 = "REVIEW"
        Case Else
            CheckNordicHullCoverage88 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicHullCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicHullCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullCoverage", Err.Number, Err.Description
    LoadNordicHullCoverage = False
End Function

Public Function CheckNordicHullCoverage15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullCoverage15 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicHullCoverage15 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullCoverage15 = "REVIEW"
        Case Else
            CheckNordicHullCoverage15 = "OK"
    End Select
End Function

Public Function CheckNordicHullCoverage95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullCoverage95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicHullCoverage95 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullCoverage95 = "REVIEW"
        Case Else
            CheckNordicHullCoverage95 = "OK"
    End Select
End Function

Public Function CheckNordicHullCoverage39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullCoverage39 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicHullCoverage39 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullCoverage39 = "REVIEW"
        Case Else
            CheckNordicHullCoverage39 = "OK"
    End Select
End Function

Private Function LoadNordicHullCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicHullCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullCoverage2", Err.Number, Err.Description
    LoadNordicHullCoverage2 = False
End Function

