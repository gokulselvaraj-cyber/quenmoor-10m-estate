Attribute VB_Name = "modHullCoverage"
Option Explicit

' Module modHullCoverage - shared helpers for hull coverage

Private Const MAX_HULL_COVERAGE As Long = 1000
Private m_CoverageNo As String
Private m_HullRef As String
Private m_CreatedTs As String
Private m_LineCount As String
Private m_CountryCode As String
Private m_PerilCode As String
Private m_CurrencyCode As String
Private m_RatePct As String

Private Function LoadHullCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadHullCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCoverage", Err.Number, Err.Description
    LoadHullCoverage = False
End Function

Private Function LoadHullCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadHullCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCoverage2", Err.Number, Err.Description
    LoadHullCoverage2 = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function CheckHullCoverage52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullCoverage52 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullCoverage52 = "REFER"
        Case cAmount > cLimit
            CheckHullCoverage52 = "REVIEW"
        Case Else
            CheckHullCoverage52 = "OK"
    End Select
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Private Function LoadHullCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadHullCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullCoverage3", Err.Number, Err.Description
    LoadHullCoverage3 = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckHullCoverage42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckHullCoverage42 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullCoverage42 = "REFER"
        Case cAmount > cLimit
            CheckHullCoverage42 = "REVIEW"
        Case Else
            CheckHullCoverage42 = "OK"
    End Select
End Function

Public Function CheckHullCoverage58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckHullCoverage58 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullCoverage58 = "REFER"
        Case cAmount > cLimit
            CheckHullCoverage58 = "REVIEW"
        Case Else
            CheckHullCoverage58 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatPerilCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode2 = ""
        Exit Function
    End If
    FormatPerilCode2 = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag2 = ""
        Exit Function
    End If
    FormatApprovedFlag2 = Trim$(CStr(v))
End Function

Public Function CheckHullCoverage60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullCoverage60 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullCoverage60 = "REFER"
        Case cAmount > cLimit
            CheckHullCoverage60 = "REVIEW"
        Case Else
            CheckHullCoverage60 = "OK"
    End Select
End Function

Public Function CheckHullCoverage74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckHullCoverage74 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullCoverage74 = "REFER"
        Case cAmount > cLimit
            CheckHullCoverage74 = "REVIEW"
        Case Else
            CheckHullCoverage74 = "OK"
    End Select
End Function

Public Function FormatRatePct2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct2 = ""
        Exit Function
    End If
    FormatRatePct2 = Format$(CCur(v), "#,##0.00")
End Function

