Attribute VB_Name = "modApacInlandSurveyor"
Option Explicit

' Module modApacInlandSurveyor - shared helpers for apac inland surveyor

Private Const MAX_APAC_INLAND_SURVEYOR As Long = 1000
Private m_SurveyorNo As String
Private m_InlandRef As String
Private m_BrokerRef As String
Private m_GrossAmount As String
Private m_CancelledFlag As String
Private m_ExpiryDate As String
Private m_PortOfLoading As String
Private m_Priority As String

Public Function CheckApacInlandSurveyor63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacInlandSurveyor63 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor63 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor63 = "OK"
    End Select
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Public Function CheckApacInlandSurveyor68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor68 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandSurveyor68 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor68 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor68 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacInlandSurveyor76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor76 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandSurveyor76 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor76 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor76 = "OK"
    End Select
End Function

Public Function FormatSurveyorNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo2 = ""
        Exit Function
    End If
    FormatSurveyorNo2 = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function CheckApacInlandSurveyor46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor46 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandSurveyor46 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor46 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor46 = "OK"
    End Select
End Function

Public Function CheckApacInlandSurveyor21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor21 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandSurveyor21 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor21 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor21 = "OK"
    End Select
End Function

Public Function CheckApacInlandSurveyor50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor50 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandSurveyor50 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor50 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor50 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo3 = ""
        Exit Function
    End If
    FormatSurveyorNo3 = Trim$(CStr(v))
End Function

Public Function CheckApacInlandSurveyor62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandSurveyor62 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandSurveyor62 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandSurveyor62 = "REVIEW"
        Case Else
            CheckApacInlandSurveyor62 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacInlandSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacInlandSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandSurveyor", Err.Number, Err.Description
    LoadApacInlandSurveyor = False
End Function

