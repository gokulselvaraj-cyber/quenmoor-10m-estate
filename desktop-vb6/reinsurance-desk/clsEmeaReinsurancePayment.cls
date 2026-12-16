VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaReinsurancePayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_ReinsuranceRef As String
Private m_SettlementDate As Date
Private m_LienFlag As Boolean
Private m_VesselName As String
Private m_NetAmount As Currency
Private m_PortOfLoading As String
Private m_ContainerCount As Long
Private m_ContactEmail As String
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_SumInsured As Currency
Private m_TaxAmount As Currency

Public Property Get PaymentNo() As String
    PaymentNo = m_PaymentNo
End Property

Public Property Let PaymentNo(ByVal vNewValue As String)
    m_PaymentNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Private Function LoadEmeaReinsurancePayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsurancePayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaReinsurancePayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsurancePayment", Err.Number, Err.Description
    LoadEmeaReinsurancePayment = False
End Function

Public Function CheckEmeaReinsurancePayment89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsurancePayment89 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsurancePayment89 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsurancePayment89 = "REVIEW"
        Case Else
            CheckEmeaReinsurancePayment89 = "OK"
    End Select
End Function

Private Function LoadEmeaReinsurancePayment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsurancePayment2 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaReinsurancePayment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsurancePayment2", Err.Number, Err.Description
    LoadEmeaReinsurancePayment2 = False
End Function

Public Function CheckEmeaReinsurancePayment9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsurancePayment9 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaReinsurancePayment9 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsurancePayment9 = "REVIEW"
        Case Else
            CheckEmeaReinsurancePayment9 = "OK"
    End Select
End Function

Private Function LoadEmeaReinsurancePayment3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsurancePayment3 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaReinsurancePayment3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsurancePayment3", Err.Number, Err.Description
    LoadEmeaReinsurancePayment3 = False
End Function

Private Function LoadEmeaReinsurancePayment4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsurancePayment4 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        LoadEmeaReinsurancePayment4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsurancePayment4", Err.Number, Err.Description
    LoadEmeaReinsurancePayment4 = False
End Function

