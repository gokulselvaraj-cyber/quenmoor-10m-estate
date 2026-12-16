VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaFleetLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_FleetRef As String
Private m_SettlementDate As Date
Private m_Quantity As Long
Private m_ContainerCount As Long
Private m_GrossWeightKg As Currency
Private m_CurrencyCode As String
Private m_UpdatedTs As Date
Private m_CreatedBy As String
Private m_VoyageRef As String

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Function CheckEmeaFleetLineslip99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetLineslip99 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetLineslip99 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetLineslip99 = "REVIEW"
        Case Else
            CheckEmeaFleetLineslip99 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetLineslip82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetLineslip82 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaFleetLineslip82 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetLineslip82 = "REVIEW"
        Case Else
            CheckEmeaFleetLineslip82 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetLineslip6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetLineslip6 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetLineslip6 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetLineslip6 = "REVIEW"
        Case Else
            CheckEmeaFleetLineslip6 = "OK"
    End Select
End Function

