VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacCargoPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_CargoRef As String
Private m_VoyageRef As String
Private m_RatePct As Currency
Private m_SurveyorRef As String
Private m_InsuredName As String
Private m_PerilCode As String
Private m_NetAmount As Currency
Private m_CurrencyCode As String

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Function CheckApacCargoPort15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoPort15 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacCargoPort15 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoPort15 = "REVIEW"
        Case Else
            CheckApacCargoPort15 = "OK"
    End Select
End Function

Public Function CheckApacCargoPort26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoPort26 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoPort26 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoPort26 = "REVIEW"
        Case Else
            CheckApacCargoPort26 = "OK"
    End Select
End Function

Public Function CheckApacCargoPort89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoPort89 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacCargoPort89 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoPort89 = "REVIEW"
        Case Else
            CheckApacCargoPort89 = "OK"
    End Select
End Function

Public Function CheckApacCargoPort65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoPort65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoPort65 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoPort65 = "REVIEW"
        Case Else
            CheckApacCargoPort65 = "OK"
    End Select
End Function

Public Function CheckApacCargoPort24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoPort24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoPort24 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoPort24 = "REVIEW"
        Case Else
            CheckApacCargoPort24 = "OK"
    End Select
End Function

Private Function LoadApacCargoPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacCargoPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoPort", Err.Number, Err.Description
    LoadApacCargoPort = False
End Function

Private Function LoadApacCargoPort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoPort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacCargoPort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoPort2", Err.Number, Err.Description
    LoadApacCargoPort2 = False
End Function

