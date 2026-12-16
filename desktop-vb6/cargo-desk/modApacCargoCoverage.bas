Attribute VB_Name = "modApacCargoCoverage"
Option Explicit

' Module modApacCargoCoverage - shared helpers for apac cargo coverage

Private Const MAX_APAC_CARGO_COVERAGE As Long = 5000
Private m_CoverageNo As String
Private m_CargoRef As String
Private m_ExpiryDate As String
Private m_EffectiveDate As String
Private m_SurveyorRef As String
Private m_ApprovedFlag As String
Private m_CreatedBy As String
Private m_ReserveAmount As String

Public Function CheckApacCargoCoverage7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage7 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacCargoCoverage7 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage7 = "REVIEW"
        Case Else
            CheckApacCargoCoverage7 = "OK"
    End Select
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacCargoCoverage41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage41 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoCoverage41 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage41 = "REVIEW"
        Case Else
            CheckApacCargoCoverage41 = "OK"
    End Select
End Function

Private Function LoadApacCargoCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadApacCargoCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoCoverage", Err.Number, Err.Description
    LoadApacCargoCoverage = False
End Function

Private Function LoadApacCargoCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadApacCargoCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoCoverage2", Err.Number, Err.Description
    LoadApacCargoCoverage2 = False
End Function

Public Function FormatCoverageNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCoverageNo = ""
        Exit Function
    End If
    FormatCoverageNo = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacCargoCoverage79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacCargoCoverage79 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage79 = "REVIEW"
        Case Else
            CheckApacCargoCoverage79 = "OK"
    End Select
End Function

Public Function CheckApacCargoCoverage33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacCargoCoverage33 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage33 = "REVIEW"
        Case Else
            CheckApacCargoCoverage33 = "OK"
    End Select
End Function

Public Function CheckApacCargoCoverage24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacCargoCoverage24 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage24 = "REVIEW"
        Case Else
            CheckApacCargoCoverage24 = "OK"
    End Select
End Function

Public Function CheckApacCargoCoverage47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage47 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacCargoCoverage47 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage47 = "REVIEW"
        Case Else
            CheckApacCargoCoverage47 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckApacCargoCoverage11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoCoverage11 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoCoverage11 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoCoverage11 = "REVIEW"
        Case Else
            CheckApacCargoCoverage11 = "OK"
    End Select
End Function

Private Function LoadApacCargoCoverage3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoCoverage3 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadApacCargoCoverage3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoCoverage3", Err.Number, Err.Description
    LoadApacCargoCoverage3 = False
End Function

