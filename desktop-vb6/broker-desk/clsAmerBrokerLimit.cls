VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerBrokerLimit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LimitNo As String
Private m_BrokerRef As String
Private m_ContactEmail As String
Private m_VoyageRef As String
Private m_DeductibleAmount As Currency
Private m_ContainerCount As Long
Private m_VesselName As String
Private m_Quantity As Long
Private m_CountryCode As String
Private m_SettlementDate As Date
Private m_CancelledFlag As Boolean

Public Property Get LimitNo() As String
    LimitNo = m_LimitNo
End Property

Public Property Let LimitNo(ByVal vNewValue As String)
    m_LimitNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Function CheckAmerBrokerLimit20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerLimit20 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerLimit20 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerLimit20 = "REVIEW"
        Case Else
            CheckAmerBrokerLimit20 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerLimit52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerLimit52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerLimit52 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerLimit52 = "REVIEW"
        Case Else
            CheckAmerBrokerLimit52 = "OK"
    End Select
End Function

