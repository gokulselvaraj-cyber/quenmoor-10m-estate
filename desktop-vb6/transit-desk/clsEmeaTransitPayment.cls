VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaTransitPayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_TransitRef As String
Private m_Quantity As Long
Private m_TreatyRef As String
Private m_DeductibleAmount As Currency
Private m_Priority As Long
Private m_Remarks As String
Private m_GrossAmount As Currency
Private m_ExpiryDate As Date
Private m_CurrencyCode As String
Private m_CreatedTs As Date
Private m_CountryCode As String
Private m_TaxAmount As Currency
Private m_CreatedBy As String

Public Property Get PaymentNo() As String
    PaymentNo = m_PaymentNo
End Property

Public Property Let PaymentNo(ByVal vNewValue As String)
    m_PaymentNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Function CheckEmeaTransitPayment24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitPayment24 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaTransitPayment24 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitPayment24 = "REVIEW"
        Case Else
            CheckEmeaTransitPayment24 = "OK"
    End Select
End Function

Private Function LoadEmeaTransitPayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitPayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaTransitPayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitPayment", Err.Number, Err.Description
    LoadEmeaTransitPayment = False
End Function

Public Function CheckEmeaTransitPayment94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitPayment94 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitPayment94 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitPayment94 = "REVIEW"
        Case Else
            CheckEmeaTransitPayment94 = "OK"
    End Select
End Function

Public Function CheckEmeaTransitPayment91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitPayment91 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitPayment91 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitPayment91 = "REVIEW"
        Case Else
            CheckEmeaTransitPayment91 = "OK"
    End Select
End Function

Public Function CheckEmeaTransitPayment70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitPayment70 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaTransitPayment70 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitPayment70 = "REVIEW"
        Case Else
            CheckEmeaTransitPayment70 = "OK"
    End Select
End Function

Private Function LoadEmeaTransitPayment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitPayment2 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaTransitPayment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitPayment2", Err.Number, Err.Description
    LoadEmeaTransitPayment2 = False
End Function

