VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerInlandPayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_InlandRef As String
Private m_DeductibleAmount As Currency
Private m_SumInsured As Currency
Private m_CargoClass As String
Private m_ContainerCount As Long
Private m_GrossWeightKg As Currency
Private m_CreatedBy As String
Private m_ExpiryDate As Date
Private m_CreatedTs As Date
Private m_TaxAmount As Currency
Private m_PortOfLoading As String
Private m_PortOfDischarge As String

Public Property Get PaymentNo() As String
    PaymentNo = m_PaymentNo
End Property

Public Property Let PaymentNo(ByVal vNewValue As String)
    m_PaymentNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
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

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Function CheckAmerInlandPayment85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandPayment85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerInlandPayment85 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandPayment85 = "REVIEW"
        Case Else
            CheckAmerInlandPayment85 = "OK"
    End Select
End Function

Public Function CheckAmerInlandPayment68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandPayment68 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerInlandPayment68 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandPayment68 = "REVIEW"
        Case Else
            CheckAmerInlandPayment68 = "OK"
    End Select
End Function

Public Function CheckAmerInlandPayment76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandPayment76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerInlandPayment76 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandPayment76 = "REVIEW"
        Case Else
            CheckAmerInlandPayment76 = "OK"
    End Select
End Function

Private Function LoadAmerInlandPayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadAmerInlandPayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPayment", Err.Number, Err.Description
    LoadAmerInlandPayment = False
End Function

