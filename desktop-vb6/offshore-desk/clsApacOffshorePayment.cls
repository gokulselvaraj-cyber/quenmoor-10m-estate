VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacOffshorePayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_OffshoreRef As String
Private m_NetAmount As Currency
Private m_GrossWeightKg As Currency
Private m_ContainerCount As Long
Private m_BrokerRef As String
Private m_CurrencyCode As String
Private m_ApprovedFlag As Boolean
Private m_LineCount As Long
Private m_LienFlag As Boolean
Private m_StatusCode As String
Private m_VesselName As String

Public Property Get PaymentNo() As String
    PaymentNo = m_PaymentNo
End Property

Public Property Let PaymentNo(ByVal vNewValue As String)
    m_PaymentNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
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

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Function CheckApacOffshorePayment59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshorePayment59 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshorePayment59 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshorePayment59 = "REVIEW"
        Case Else
            CheckApacOffshorePayment59 = "OK"
    End Select
End Function

Private Function LoadApacOffshorePayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshorePayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadApacOffshorePayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshorePayment", Err.Number, Err.Description
    LoadApacOffshorePayment = False
End Function

Public Function CheckApacOffshorePayment25(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshorePayment25 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshorePayment25 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshorePayment25 = "REVIEW"
        Case Else
            CheckApacOffshorePayment25 = "OK"
    End Select
End Function

Private Function LoadApacOffshorePayment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshorePayment2 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadApacOffshorePayment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshorePayment2", Err.Number, Err.Description
    LoadApacOffshorePayment2 = False
End Function

Public Function CheckApacOffshorePayment27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshorePayment27 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshorePayment27 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshorePayment27 = "REVIEW"
        Case Else
            CheckApacOffshorePayment27 = "OK"
    End Select
End Function

Public Function CheckApacOffshorePayment29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshorePayment29 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshorePayment29 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshorePayment29 = "REVIEW"
        Case Else
            CheckApacOffshorePayment29 = "OK"
    End Select
End Function

Public Function CheckApacOffshorePayment36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshorePayment36 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshorePayment36 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshorePayment36 = "REVIEW"
        Case Else
            CheckApacOffshorePayment36 = "OK"
    End Select
End Function

Public Function CheckApacOffshorePayment47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshorePayment47 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshorePayment47 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshorePayment47 = "REVIEW"
        Case Else
            CheckApacOffshorePayment47 = "OK"
    End Select
End Function

