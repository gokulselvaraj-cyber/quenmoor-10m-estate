VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacOffshoreDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_OffshoreRef As String
Private m_ExpiryDate As Date
Private m_Priority As Long
Private m_CreatedBy As String
Private m_GrossWeightKg As Currency
Private m_InsuredName As String
Private m_StatusCode As String
Private m_ContainerCount As Long
Private m_VoyageRef As String
Private m_GrossAmount As Currency
Private m_NetAmount As Currency
Private m_TaxAmount As Currency
Private m_BrokerRef As String

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Function CheckApacOffshoreDeductible24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible24 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreDeductible24 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible24 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible24 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreDeductible82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible82 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreDeductible82 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible82 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible82 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreDeductible33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreDeductible33 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible33 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible33 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreDeductible37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreDeductible37 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible37 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible37 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreDeductible69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible69 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreDeductible69 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible69 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible69 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreDeductible65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible65 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreDeductible65 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible65 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible65 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreDeductible10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreDeductible10 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreDeductible10 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreDeductible10 = "REVIEW"
        Case Else
            CheckApacOffshoreDeductible10 = "OK"
    End Select
End Function

