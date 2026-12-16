VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacFleetPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_FleetRef As String
Private m_CancelledFlag As Boolean
Private m_TreatyRef As String
Private m_CurrencyCode As String
Private m_SurveyorRef As String
Private m_VesselName As String
Private m_LienFlag As Boolean
Private m_ContainerCount As Long
Private m_BrokerRef As String

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Function CheckApacFleetPremium48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium48 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetPremium48 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium48 = "REVIEW"
        Case Else
            CheckApacFleetPremium48 = "OK"
    End Select
End Function

Public Function CheckApacFleetPremium16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium16 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetPremium16 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium16 = "REVIEW"
        Case Else
            CheckApacFleetPremium16 = "OK"
    End Select
End Function

Public Function CheckApacFleetPremium32(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium32 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetPremium32 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium32 = "REVIEW"
        Case Else
            CheckApacFleetPremium32 = "OK"
    End Select
End Function

Public Function CheckApacFleetPremium5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium5 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacFleetPremium5 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium5 = "REVIEW"
        Case Else
            CheckApacFleetPremium5 = "OK"
    End Select
End Function

Public Function CheckApacFleetPremium44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium44 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacFleetPremium44 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium44 = "REVIEW"
        Case Else
            CheckApacFleetPremium44 = "OK"
    End Select
End Function

Private Function LoadApacFleetPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacFleetPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetPremium", Err.Number, Err.Description
    LoadApacFleetPremium = False
End Function

Public Function CheckApacFleetPremium78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium78 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetPremium78 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium78 = "REVIEW"
        Case Else
            CheckApacFleetPremium78 = "OK"
    End Select
End Function

Private Function LoadApacFleetPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacFleetPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetPremium2", Err.Number, Err.Description
    LoadApacFleetPremium2 = False
End Function

Public Function CheckApacFleetPremium94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetPremium94 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacFleetPremium94 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetPremium94 = "REVIEW"
        Case Else
            CheckApacFleetPremium94 = "OK"
    End Select
End Function

Private Function LoadApacFleetPremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetPremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacFleetPremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetPremium3", Err.Number, Err.Description
    LoadApacFleetPremium3 = False
End Function

