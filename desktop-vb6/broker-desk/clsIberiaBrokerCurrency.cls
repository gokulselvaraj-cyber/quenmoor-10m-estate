VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaBrokerCurrency"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_CurrencyNo As String
Private m_BrokerRef As String
Private m_VesselName As String
Private m_CurrencyCode As String
Private m_ExpiryDate As Date
Private m_Quantity As Long
Private m_SettlementDate As Date
Private m_DeductibleAmount As Currency
Private m_CargoClass As String

Public Property Get CurrencyNo() As String
    CurrencyNo = m_CurrencyNo
End Property

Public Property Let CurrencyNo(ByVal vNewValue As String)
    m_CurrencyNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Private Function LoadIberiaBrokerCurrency(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerCurrency = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaBrokerCurrency = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerCurrency", Err.Number, Err.Description
    LoadIberiaBrokerCurrency = False
End Function

Private Function LoadIberiaBrokerCurrency2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerCurrency2 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaBrokerCurrency2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerCurrency2", Err.Number, Err.Description
    LoadIberiaBrokerCurrency2 = False
End Function

Public Function CheckIberiaBrokerCurrency70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerCurrency70 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerCurrency70 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerCurrency70 = "REVIEW"
        Case Else
            CheckIberiaBrokerCurrency70 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerCurrency17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerCurrency17 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaBrokerCurrency17 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerCurrency17 = "REVIEW"
        Case Else
            CheckIberiaBrokerCurrency17 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerCurrency23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerCurrency23 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerCurrency23 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerCurrency23 = "REVIEW"
        Case Else
            CheckIberiaBrokerCurrency23 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerCurrency24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerCurrency24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerCurrency24 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerCurrency24 = "REVIEW"
        Case Else
            CheckIberiaBrokerCurrency24 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerCurrency6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerCurrency6 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerCurrency6 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerCurrency6 = "REVIEW"
        Case Else
            CheckIberiaBrokerCurrency6 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerCurrency90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerCurrency90 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerCurrency90 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerCurrency90 = "REVIEW"
        Case Else
            CheckIberiaBrokerCurrency90 = "OK"
    End Select
End Function

