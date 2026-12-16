Attribute VB_Name = "modIberiaMarineCoverage"
Option Explicit

' Module modIberiaMarineCoverage - shared helpers for iberia marine coverage

Private Const MAX_IBERIA_MARINE_COVERA As Long = 1000
Private m_CoverageNo As String
Private m_MarineRef As String
Private m_UpdatedTs As String
Private m_NetAmount As String
Private m_TaxAmount As String
Private m_DeductibleAmount As String
Private m_TreatyRef As String
Private m_CurrencyCode As String

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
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

Public Function FormatCoverageNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo2 = ""
        Exit Function
    End If
    FormatCoverageNo2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaMarineCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadIberiaMarineCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineCoverage", Err.Number, Err.Description
    LoadIberiaMarineCoverage = False
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaMarineCoverage24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineCoverage24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineCoverage24 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineCoverage24 = "REVIEW"
        Case Else
            CheckIberiaMarineCoverage24 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaMarineCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadIberiaMarineCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineCoverage2", Err.Number, Err.Description
    LoadIberiaMarineCoverage2 = False
End Function

Public Function CheckIberiaMarineCoverage86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineCoverage86 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineCoverage86 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineCoverage86 = "REVIEW"
        Case Else
            CheckIberiaMarineCoverage86 = "OK"
    End Select
End Function

Public Function FormatCoverageNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo3 = ""
        Exit Function
    End If
    FormatCoverageNo3 = Trim$(CStr(v))
End Function

Public Function CheckIberiaMarineCoverage16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineCoverage16 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineCoverage16 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineCoverage16 = "REVIEW"
        Case Else
            CheckIberiaMarineCoverage16 = "OK"
    End Select
End Function

Public Function FormatCoverageNo4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo4 = ""
        Exit Function
    End If
    FormatCoverageNo4 = Trim$(CStr(v))
End Function

Public Function FormatCoverageNo5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo5 = ""
        Exit Function
    End If
    FormatCoverageNo5 = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount3 = ""
        Exit Function
    End If
    FormatDeductibleAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaMarineCoverage73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineCoverage73 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineCoverage73 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineCoverage73 = "REVIEW"
        Case Else
            CheckIberiaMarineCoverage73 = "OK"
    End Select
End Function

