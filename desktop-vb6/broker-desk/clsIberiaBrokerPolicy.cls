VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaBrokerPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_BrokerRef As String
Private m_InsuredName As String
Private m_CreatedTs As Date
Private m_StatusCode As String
Private m_GrossAmount As Currency
Private m_PortOfLoading As String
Private m_CancelledFlag As Boolean
Private m_Quantity As Long

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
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

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Function CheckIberiaBrokerPolicy81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPolicy81 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaBrokerPolicy81 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPolicy81 = "REVIEW"
        Case Else
            CheckIberiaBrokerPolicy81 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPolicy90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPolicy90 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerPolicy90 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPolicy90 = "REVIEW"
        Case Else
            CheckIberiaBrokerPolicy90 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPolicy27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPolicy27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerPolicy27 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPolicy27 = "REVIEW"
        Case Else
            CheckIberiaBrokerPolicy27 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPolicy79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPolicy79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaBrokerPolicy79 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPolicy79 = "REVIEW"
        Case Else
            CheckIberiaBrokerPolicy79 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPolicy88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPolicy88 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaBrokerPolicy88 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPolicy88 = "REVIEW"
        Case Else
            CheckIberiaBrokerPolicy88 = "OK"
    End Select
End Function

Private Function LoadIberiaBrokerPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaBrokerPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerPolicy", Err.Number, Err.Description
    LoadIberiaBrokerPolicy = False
End Function

Private Function LoadIberiaBrokerPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadIberiaBrokerPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerPolicy2", Err.Number, Err.Description
    LoadIberiaBrokerPolicy2 = False
End Function

