Attribute VB_Name = "modAmerOffshoreCoverage"
Option Explicit

' Module modAmerOffshoreCoverage - shared helpers for amer offshore coverage

Private Const MAX_AMER_OFFSHORE_COVERA As Long = 20000
Private m_CoverageNo As String
Private m_OffshoreRef As String
Private m_GrossAmount As String
Private m_DeductibleAmount As String
Private m_Remarks As String
Private m_PerilCode As String
Private m_CargoClass As String
Private m_GrossWeightKg As String

Public Function CheckAmerOffshoreCoverage91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreCoverage91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreCoverage91 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreCoverage91 = "REVIEW"
        Case Else
            CheckAmerOffshoreCoverage91 = "OK"
    End Select
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerOffshoreCoverage46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreCoverage46 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreCoverage46 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreCoverage46 = "REVIEW"
        Case Else
            CheckAmerOffshoreCoverage46 = "OK"
    End Select
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerOffshoreCoverage8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreCoverage8 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreCoverage8 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreCoverage8 = "REVIEW"
        Case Else
            CheckAmerOffshoreCoverage8 = "OK"
    End Select
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function CheckAmerOffshoreCoverage28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreCoverage28 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreCoverage28 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreCoverage28 = "REVIEW"
        Case Else
            CheckAmerOffshoreCoverage28 = "OK"
    End Select
End Function

Private Function LoadAmerOffshoreCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadAmerOffshoreCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreCoverage", Err.Number, Err.Description
    LoadAmerOffshoreCoverage = False
End Function

