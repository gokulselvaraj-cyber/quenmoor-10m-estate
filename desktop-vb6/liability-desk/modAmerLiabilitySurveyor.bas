Attribute VB_Name = "modAmerLiabilitySurveyor"
Option Explicit

' Module modAmerLiabilitySurveyor - shared helpers for amer liability surveyor

Private Const MAX_AMER_LIABILITY_SURVE As Long = 5000
Private m_SurveyorNo As String
Private m_LiabilityRef As String
Private m_Remarks As String
Private m_CurrencyCode As String
Private m_TaxAmount As String
Private m_CreatedBy As String
Private m_LineCount As String
Private m_PerilCode As String

Public Function CheckAmerLiabilitySurveyor20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilitySurveyor20 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerLiabilitySurveyor20 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilitySurveyor20 = "REVIEW"
        Case Else
            CheckAmerLiabilitySurveyor20 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckAmerLiabilitySurveyor87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilitySurveyor87 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerLiabilitySurveyor87 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilitySurveyor87 = "REVIEW"
        Case Else
            CheckAmerLiabilitySurveyor87 = "OK"
    End Select
End Function

Private Function LoadAmerLiabilitySurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilitySurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerLiabilitySurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilitySurveyor", Err.Number, Err.Description
    LoadAmerLiabilitySurveyor = False
End Function

Public Function CheckAmerLiabilitySurveyor36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilitySurveyor36 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerLiabilitySurveyor36 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilitySurveyor36 = "REVIEW"
        Case Else
            CheckAmerLiabilitySurveyor36 = "OK"
    End Select
End Function

Private Function LoadAmerLiabilitySurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilitySurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerLiabilitySurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilitySurveyor2", Err.Number, Err.Description
    LoadAmerLiabilitySurveyor2 = False
End Function

Private Function LoadAmerLiabilitySurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilitySurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerLiabilitySurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilitySurveyor3", Err.Number, Err.Description
    LoadAmerLiabilitySurveyor3 = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

