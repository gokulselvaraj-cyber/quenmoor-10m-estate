Attribute VB_Name = "modAmerBrokerSurveyor"
Option Explicit

' Module modAmerBrokerSurveyor - shared helpers for amer broker surveyor

Private Const MAX_AMER_BROKER_SURVEYOR As Long = 5000
Private m_SurveyorNo As String
Private m_BrokerRef As String
Private m_NetAmount As String
Private m_CancelledFlag As String
Private m_LienFlag As String
Private m_SurveyorRef As String
Private m_CreatedBy As String
Private m_PortOfDischarge As String

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSurveyorNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorNo = ""
        Exit Function
    End If
    FormatSurveyorNo = Trim$(CStr(v))
End Function

Public Function CheckAmerBrokerSurveyor4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSurveyor4 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerSurveyor4 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSurveyor4 = "REVIEW"
        Case Else
            CheckAmerBrokerSurveyor4 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerSurveyor7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSurveyor7 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerSurveyor7 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSurveyor7 = "REVIEW"
        Case Else
            CheckAmerBrokerSurveyor7 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerSurveyor21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSurveyor21 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerSurveyor21 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSurveyor21 = "REVIEW"
        Case Else
            CheckAmerBrokerSurveyor21 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadAmerBrokerSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSurveyor", Err.Number, Err.Description
    LoadAmerBrokerSurveyor = False
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckAmerBrokerSurveyor27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSurveyor27 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerSurveyor27 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSurveyor27 = "REVIEW"
        Case Else
            CheckAmerBrokerSurveyor27 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadAmerBrokerSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSurveyor2", Err.Number, Err.Description
    LoadAmerBrokerSurveyor2 = False
End Function

Private Function LoadAmerBrokerSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadAmerBrokerSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSurveyor3", Err.Number, Err.Description
    LoadAmerBrokerSurveyor3 = False
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Public Function CheckAmerBrokerSurveyor57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSurveyor57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerSurveyor57 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSurveyor57 = "REVIEW"
        Case Else
            CheckAmerBrokerSurveyor57 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerSurveyor67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerSurveyor67 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerBrokerSurveyor67 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerSurveyor67 = "REVIEW"
        Case Else
            CheckAmerBrokerSurveyor67 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerSurveyor4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerSurveyor4 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadAmerBrokerSurveyor4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerSurveyor4", Err.Number, Err.Description
    LoadAmerBrokerSurveyor4 = False
End Function

