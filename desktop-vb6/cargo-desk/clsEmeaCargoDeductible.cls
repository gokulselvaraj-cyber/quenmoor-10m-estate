VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaCargoDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_CargoRef As String
Private m_EffectiveDate As Date
Private m_Quantity As Long
Private m_VoyageRef As String
Private m_TreatyRef As String
Private m_BrokerRef As String
Private m_UpdatedTs As Date
Private m_StatusCode As String
Private m_RatePct As Currency
Private m_SumInsured As Currency
Private m_CancelledFlag As Boolean

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Function CheckEmeaCargoDeductible17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDeductible17 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaCargoDeductible17 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDeductible17 = "REVIEW"
        Case Else
            CheckEmeaCargoDeductible17 = "OK"
    End Select
End Function

Public Function CheckEmeaCargoDeductible56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDeductible56 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaCargoDeductible56 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDeductible56 = "REVIEW"
        Case Else
            CheckEmeaCargoDeductible56 = "OK"
    End Select
End Function

Public Function CheckEmeaCargoDeductible79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDeductible79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaCargoDeductible79 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDeductible79 = "REVIEW"
        Case Else
            CheckEmeaCargoDeductible79 = "OK"
    End Select
End Function

Public Function CheckEmeaCargoDeductible1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDeductible1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaCargoDeductible1 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDeductible1 = "REVIEW"
        Case Else
            CheckEmeaCargoDeductible1 = "OK"
    End Select
End Function

Public Function CheckEmeaCargoDeductible24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDeductible24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaCargoDeductible24 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDeductible24 = "REVIEW"
        Case Else
            CheckEmeaCargoDeductible24 = "OK"
    End Select
End Function

Public Function CheckEmeaCargoDeductible78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaCargoDeductible78 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaCargoDeductible78 = "REFER"
        Case cAmount > cLimit
            CheckEmeaCargoDeductible78 = "REVIEW"
        Case Else
            CheckEmeaCargoDeductible78 = "OK"
    End Select
End Function

