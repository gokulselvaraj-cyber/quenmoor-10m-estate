VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaLiabilityPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_LiabilityRef As String
Private m_NetAmount As Currency
Private m_EffectiveDate As Date
Private m_BrokerRef As String
Private m_ContactEmail As String
Private m_TaxAmount As Currency
Private m_SurveyorRef As String
Private m_CreatedTs As Date
Private m_UpdatedTs As Date
Private m_CancelledFlag As Boolean
Private m_StatusCode As String
Private m_GrossAmount As Currency
Private m_CurrencyCode As String

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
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

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Function CheckEmeaLiabilityPolicy41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityPolicy41 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityPolicy41 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityPolicy41 = "REVIEW"
        Case Else
            CheckEmeaLiabilityPolicy41 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityPolicy72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityPolicy72 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityPolicy72 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityPolicy72 = "REVIEW"
        Case Else
            CheckEmeaLiabilityPolicy72 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityPolicy42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityPolicy42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityPolicy42 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityPolicy42 = "REVIEW"
        Case Else
            CheckEmeaLiabilityPolicy42 = "OK"
    End Select
End Function

