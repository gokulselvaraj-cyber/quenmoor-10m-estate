Attribute VB_Name = "modIberiaBrokerSurveyor"
Option Explicit

' Module modIberiaBrokerSurveyor - shared helpers for iberia broker surveyor

Private Const MAX_IBERIA_BROKER_SURVEY As Long = 1000
Private m_SurveyorNo As String
Private m_BrokerRef As String
Private m_EffectiveDate As String
Private m_InsuredName As String
Private m_CargoClass As String
Private m_RatePct As String
Private m_StatusCode As String
Private m_TaxAmount As String

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaBrokerSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadIberiaBrokerSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerSurveyor", Err.Number, Err.Description
    LoadIberiaBrokerSurveyor = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckIberiaBrokerSurveyor97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerSurveyor97 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerSurveyor97 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerSurveyor97 = "REVIEW"
        Case Else
            CheckIberiaBrokerSurveyor97 = "OK"
    End Select
End Function

Private Function LoadIberiaBrokerSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadIberiaBrokerSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerSurveyor2", Err.Number, Err.Description
    LoadIberiaBrokerSurveyor2 = False
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaBrokerSurveyor25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerSurveyor25 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerSurveyor25 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerSurveyor25 = "REVIEW"
        Case Else
            CheckIberiaBrokerSurveyor25 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerSurveyor43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerSurveyor43 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerSurveyor43 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerSurveyor43 = "REVIEW"
        Case Else
            CheckIberiaBrokerSurveyor43 = "OK"
    End Select
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaBrokerSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadIberiaBrokerSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerSurveyor3", Err.Number, Err.Description
    LoadIberiaBrokerSurveyor3 = False
End Function

Public Function CheckIberiaBrokerSurveyor18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerSurveyor18 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaBrokerSurveyor18 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerSurveyor18 = "REVIEW"
        Case Else
            CheckIberiaBrokerSurveyor18 = "OK"
    End Select
End Function

Private Function LoadIberiaBrokerSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadIberiaBrokerSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerSurveyor4", Err.Number, Err.Description
    LoadIberiaBrokerSurveyor4 = False
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Private Function LoadIberiaBrokerSurveyor5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerSurveyor5 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadIberiaBrokerSurveyor5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerSurveyor5", Err.Number, Err.Description
    LoadIberiaBrokerSurveyor5 = False
End Function

