VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicReinsuranceStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_ReinsuranceRef As String
Private m_PerilCode As String
Private m_CreatedBy As String
Private m_Quantity As Long
Private m_NetAmount As Currency
Private m_CancelledFlag As Boolean
Private m_ContactEmail As String
Private m_PortOfDischarge As String
Private m_ApprovedFlag As Boolean
Private m_DeductibleAmount As Currency

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Function CheckNordicReinsuranceStatement76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceStatement76 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicReinsuranceStatement76 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceStatement76 = "REVIEW"
        Case Else
            CheckNordicReinsuranceStatement76 = "OK"
    End Select
End Function

Public Function CheckNordicReinsuranceStatement13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceStatement13 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceStatement13 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceStatement13 = "REVIEW"
        Case Else
            CheckNordicReinsuranceStatement13 = "OK"
    End Select
End Function

Public Function CheckNordicReinsuranceStatement70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceStatement70 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceStatement70 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceStatement70 = "REVIEW"
        Case Else
            CheckNordicReinsuranceStatement70 = "OK"
    End Select
End Function

