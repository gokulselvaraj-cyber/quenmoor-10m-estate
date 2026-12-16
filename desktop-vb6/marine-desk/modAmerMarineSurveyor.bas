Attribute VB_Name = "modAmerMarineSurveyor"
Option Explicit

' Module modAmerMarineSurveyor - shared helpers for amer marine surveyor

Private Const MAX_AMER_MARINE_SURVEYOR As Long = 500
Private m_SurveyorNo As String
Private m_MarineRef As String
Private m_PortOfLoading As String
Private m_RatePct As String
Private m_InsuredName As String
Private m_CurrencyCode As String
Private m_EffectiveDate As String
Private m_PerilCode As String

Public Function CheckAmerMarineSurveyor78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineSurveyor78 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineSurveyor78 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineSurveyor78 = "REVIEW"
        Case Else
            CheckAmerMarineSurveyor78 = "OK"
    End Select
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Public Function CheckAmerMarineSurveyor52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineSurveyor52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineSurveyor52 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineSurveyor52 = "REVIEW"
        Case Else
            CheckAmerMarineSurveyor52 = "OK"
    End Select
End Function

Public Function CheckAmerMarineSurveyor45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineSurveyor45 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineSurveyor45 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineSurveyor45 = "REVIEW"
        Case Else
            CheckAmerMarineSurveyor45 = "OK"
    End Select
End Function

Private Function LoadAmerMarineSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerMarineSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineSurveyor", Err.Number, Err.Description
    LoadAmerMarineSurveyor = False
End Function

Public Function CheckAmerMarineSurveyor39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineSurveyor39 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineSurveyor39 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineSurveyor39 = "REVIEW"
        Case Else
            CheckAmerMarineSurveyor39 = "OK"
    End Select
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadAmerMarineSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerMarineSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineSurveyor2", Err.Number, Err.Description
    LoadAmerMarineSurveyor2 = False
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerMarineSurveyor63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineSurveyor63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineSurveyor63 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineSurveyor63 = "REVIEW"
        Case Else
            CheckAmerMarineSurveyor63 = "OK"
    End Select
End Function

Public Function CheckAmerMarineSurveyor56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineSurveyor56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineSurveyor56 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineSurveyor56 = "REVIEW"
        Case Else
            CheckAmerMarineSurveyor56 = "OK"
    End Select
End Function

Private Function LoadAmerMarineSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerMarineSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineSurveyor3", Err.Number, Err.Description
    LoadAmerMarineSurveyor3 = False
End Function

