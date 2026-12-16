Attribute VB_Name = "modEmeaLiabilitySurveyor"
Option Explicit

' Module modEmeaLiabilitySurveyor - shared helpers for emea liability surveyor

Private Const MAX_EMEA_LIABILITY_SURVE As Long = 500
Private m_SurveyorNo As String
Private m_LiabilityRef As String
Private m_EffectiveDate As String
Private m_LineCount As String
Private m_CreatedBy As String
Private m_SumInsured As String
Private m_InsuredName As String
Private m_ExpiryDate As String

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilitySurveyor56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilitySurveyor56 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor56 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor56 = "OK"
    End Select
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilitySurveyor15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilitySurveyor15 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor15 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor15 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilitySurveyor90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor90 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaLiabilitySurveyor90 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor90 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor90 = "OK"
    End Select
End Function

Public Function FormatSurveyorNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo2 = ""
        Exit Function
    End If
    FormatSurveyorNo2 = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckEmeaLiabilitySurveyor68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor68 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilitySurveyor68 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor68 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor68 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilitySurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilitySurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaLiabilitySurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilitySurveyor", Err.Number, Err.Description
    LoadEmeaLiabilitySurveyor = False
End Function

Public Function CheckEmeaLiabilitySurveyor65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor65 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilitySurveyor65 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor65 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor65 = "OK"
    End Select
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatExpiryDate3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate3 = ""
        Exit Function
    End If
    FormatExpiryDate3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatExpiryDate4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate4 = ""
        Exit Function
    End If
    FormatExpiryDate4 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLiabilityRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef2 = ""
        Exit Function
    End If
    FormatLiabilityRef2 = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate5 = ""
        Exit Function
    End If
    FormatExpiryDate5 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaLiabilitySurveyor66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor66 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaLiabilitySurveyor66 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor66 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor66 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilitySurveyor58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilitySurveyor58 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaLiabilitySurveyor58 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilitySurveyor58 = "REVIEW"
        Case Else
            CheckEmeaLiabilitySurveyor58 = "OK"
    End Select
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaLiabilitySurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilitySurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaLiabilitySurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilitySurveyor2", Err.Number, Err.Description
    LoadEmeaLiabilitySurveyor2 = False
End Function

