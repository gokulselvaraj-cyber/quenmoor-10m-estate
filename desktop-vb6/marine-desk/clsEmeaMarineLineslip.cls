VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaMarineLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_MarineRef As String
Private m_BrokerRef As String
Private m_CreatedBy As String
Private m_CountryCode As String
Private m_ContainerCount As Long
Private m_SettlementDate As Date
Private m_NetAmount As Currency
Private m_Quantity As Long
Private m_PerilCode As String
Private m_CancelledFlag As Boolean
Private m_InsuredName As String
Private m_LienFlag As Boolean

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Private Function LoadEmeaMarineLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadEmeaMarineLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineLineslip", Err.Number, Err.Description
    LoadEmeaMarineLineslip = False
End Function

Public Function CheckEmeaMarineLineslip40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineLineslip40 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaMarineLineslip40 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineLineslip40 = "REVIEW"
        Case Else
            CheckEmeaMarineLineslip40 = "OK"
    End Select
End Function

Public Function CheckEmeaMarineLineslip49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaMarineLineslip49 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaMarineLineslip49 = "REFER"
        Case cAmount > cLimit
            CheckEmeaMarineLineslip49 = "REVIEW"
        Case Else
            CheckEmeaMarineLineslip49 = "OK"
    End Select
End Function

Private Function LoadEmeaMarineLineslip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineLineslip2 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadEmeaMarineLineslip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineLineslip2", Err.Number, Err.Description
    LoadEmeaMarineLineslip2 = False
End Function

Private Function LoadEmeaMarineLineslip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_MARINE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaMarineLineslip3 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadEmeaMarineLineslip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaMarineLineslip3", Err.Number, Err.Description
    LoadEmeaMarineLineslip3 = False
End Function

