VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaBrokerPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_BrokerRef As String
Private m_ContainerCount As Long
Private m_VoyageRef As String
Private m_TreatyRef As String
Private m_CreatedBy As String
Private m_NetAmount As Currency
Private m_Priority As Long
Private m_CancelledFlag As Boolean
Private m_ExpiryDate As Date
Private m_PerilCode As String
Private m_DeductibleAmount As Currency
Private m_TaxAmount As Currency
Private m_StatusCode As String

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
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

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Function CheckIberiaBrokerPort52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPort52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaBrokerPort52 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPort52 = "REVIEW"
        Case Else
            CheckIberiaBrokerPort52 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPort61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPort61 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerPort61 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPort61 = "REVIEW"
        Case Else
            CheckIberiaBrokerPort61 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPort95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPort95 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerPort95 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPort95 = "REVIEW"
        Case Else
            CheckIberiaBrokerPort95 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPort45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPort45 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerPort45 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPort45 = "REVIEW"
        Case Else
            CheckIberiaBrokerPort45 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerPort48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerPort48 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaBrokerPort48 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerPort48 = "REVIEW"
        Case Else
            CheckIberiaBrokerPort48 = "OK"
    End Select
End Function

Private Function LoadIberiaBrokerPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadIberiaBrokerPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerPort", Err.Number, Err.Description
    LoadIberiaBrokerPort = False
End Function

