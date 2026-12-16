VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicStoragePayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_StorageRef As String
Private m_PortOfDischarge As String
Private m_PortOfLoading As String
Private m_NetAmount As Currency
Private m_Quantity As Long
Private m_BrokerRef As String
Private m_StatusCode As String
Private m_InsuredName As String
Private m_CargoClass As String
Private m_TreatyRef As String

Public Property Get PaymentNo() As String
    PaymentNo = m_PaymentNo
End Property

Public Property Let PaymentNo(ByVal vNewValue As String)
    m_PaymentNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Function CheckNordicStoragePayment13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment13 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStoragePayment13 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment13 = "REVIEW"
        Case Else
            CheckNordicStoragePayment13 = "OK"
    End Select
End Function

Public Function CheckNordicStoragePayment96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment96 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStoragePayment96 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment96 = "REVIEW"
        Case Else
            CheckNordicStoragePayment96 = "OK"
    End Select
End Function

Public Function CheckNordicStoragePayment58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment58 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStoragePayment58 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment58 = "REVIEW"
        Case Else
            CheckNordicStoragePayment58 = "OK"
    End Select
End Function

Public Function CheckNordicStoragePayment582(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment582 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStoragePayment582 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment582 = "REVIEW"
        Case Else
            CheckNordicStoragePayment582 = "OK"
    End Select
End Function

Public Function CheckNordicStoragePayment68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment68 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStoragePayment68 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment68 = "REVIEW"
        Case Else
            CheckNordicStoragePayment68 = "OK"
    End Select
End Function

Public Function CheckNordicStoragePayment95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStoragePayment95 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment95 = "REVIEW"
        Case Else
            CheckNordicStoragePayment95 = "OK"
    End Select
End Function

Public Function CheckNordicStoragePayment9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicStoragePayment9 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicStoragePayment9 = "REFER"
        Case cAmount > cLimit
            CheckNordicStoragePayment9 = "REVIEW"
        Case Else
            CheckNordicStoragePayment9 = "OK"
    End Select
End Function

Private Function LoadNordicStoragePayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStoragePayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadNordicStoragePayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStoragePayment", Err.Number, Err.Description
    LoadNordicStoragePayment = False
End Function

Private Function LoadNordicStoragePayment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStoragePayment2 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadNordicStoragePayment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStoragePayment2", Err.Number, Err.Description
    LoadNordicStoragePayment2 = False
End Function

