VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerStoragePayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_StorageRef As String
Private m_LineCount As Long
Private m_CurrencyCode As String
Private m_TaxAmount As Currency
Private m_PortOfLoading As String
Private m_CreatedBy As String
Private m_GrossAmount As Currency
Private m_Remarks As String
Private m_StatusCode As String
Private m_LienFlag As Boolean
Private m_CargoClass As String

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

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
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

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Function CheckAmerStoragePayment40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStoragePayment40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStoragePayment40 = "REFER"
        Case cAmount > cLimit
            CheckAmerStoragePayment40 = "REVIEW"
        Case Else
            CheckAmerStoragePayment40 = "OK"
    End Select
End Function

Private Function LoadAmerStoragePayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStoragePayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadAmerStoragePayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStoragePayment", Err.Number, Err.Description
    LoadAmerStoragePayment = False
End Function

Private Function LoadAmerStoragePayment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStoragePayment2 = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadAmerStoragePayment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStoragePayment2", Err.Number, Err.Description
    LoadAmerStoragePayment2 = False
End Function

