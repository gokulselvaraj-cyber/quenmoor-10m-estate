VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaFleetPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_FleetRef As String
Private m_LienFlag As Boolean
Private m_VoyageRef As String
Private m_BrokerRef As String
Private m_ContactEmail As String
Private m_StatusCode As String
Private m_CargoClass As String
Private m_CreatedTs As Date
Private m_Priority As Long
Private m_SurveyorRef As String
Private m_GrossAmount As Currency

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

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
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

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Function CheckEmeaFleetPremium35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetPremium35 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetPremium35 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetPremium35 = "REVIEW"
        Case Else
            CheckEmeaFleetPremium35 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetPremium352(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetPremium352 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetPremium352 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetPremium352 = "REVIEW"
        Case Else
            CheckEmeaFleetPremium352 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetPremium6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetPremium6 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetPremium6 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetPremium6 = "REVIEW"
        Case Else
            CheckEmeaFleetPremium6 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetPremium58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetPremium58 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetPremium58 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetPremium58 = "REVIEW"
        Case Else
            CheckEmeaFleetPremium58 = "OK"
    End Select
End Function

