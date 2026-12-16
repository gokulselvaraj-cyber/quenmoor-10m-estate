Attribute VB_Name = "modIberiaLiabilityCoverage"
Option Explicit

' Module modIberiaLiabilityCoverage - shared helpers for iberia liability coverage

Private Const MAX_IBERIA_LIABILITY_COV As Long = 1000
Private m_CoverageNo As String
Private m_LiabilityRef As String
Private m_CreatedTs As String
Private m_ReserveAmount As String
Private m_DeductibleAmount As String
Private m_SurveyorRef As String
Private m_PortOfLoading As String
Private m_Quantity As String

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckIberiaLiabilityCoverage52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityCoverage52 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityCoverage52 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityCoverage52 = "REVIEW"
        Case Else
            CheckIberiaLiabilityCoverage52 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaLiabilityCoverage17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityCoverage17 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityCoverage17 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityCoverage17 = "REVIEW"
        Case Else
            CheckIberiaLiabilityCoverage17 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading2 = ""
        Exit Function
    End If
    FormatPortOfLoading2 = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaLiabilityCoverage95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityCoverage95 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityCoverage95 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityCoverage95 = "REVIEW"
        Case Else
            CheckIberiaLiabilityCoverage95 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadIberiaLiabilityCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityCoverage", Err.Number, Err.Description
    LoadIberiaLiabilityCoverage = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function CheckIberiaLiabilityCoverage23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityCoverage23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityCoverage23 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityCoverage23 = "REVIEW"
        Case Else
            CheckIberiaLiabilityCoverage23 = "OK"
    End Select
End Function

Public Function CheckIberiaLiabilityCoverage77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityCoverage77 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityCoverage77 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityCoverage77 = "REVIEW"
        Case Else
            CheckIberiaLiabilityCoverage77 = "OK"
    End Select
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

