VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerHullPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_HullRef As String
Private m_GrossWeightKg As Currency
Private m_Remarks As String
Private m_SurveyorRef As String
Private m_DeductibleAmount As Currency
Private m_LienFlag As Boolean
Private m_ContactEmail As String
Private m_ExpiryDate As Date

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Function CheckAmerHullPort19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullPort19 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerHullPort19 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullPort19 = "REVIEW"
        Case Else
            CheckAmerHullPort19 = "OK"
    End Select
End Function

Public Function CheckAmerHullPort75(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullPort75 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerHullPort75 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullPort75 = "REVIEW"
        Case Else
            CheckAmerHullPort75 = "OK"
    End Select
End Function

Public Function CheckAmerHullPort14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullPort14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerHullPort14 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullPort14 = "REVIEW"
        Case Else
            CheckAmerHullPort14 = "OK"
    End Select
End Function

