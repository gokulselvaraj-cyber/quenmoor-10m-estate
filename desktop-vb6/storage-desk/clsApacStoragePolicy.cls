VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacStoragePolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_StorageRef As String
Private m_PortOfLoading As String
Private m_Priority As Long
Private m_VoyageRef As String
Private m_DeductibleAmount As Currency
Private m_BrokerRef As String
Private m_LineCount As Long
Private m_EffectiveDate As Date
Private m_Quantity As Long
Private m_TaxAmount As Currency
Private m_GrossAmount As Currency
Private m_VesselName As String
Private m_ReserveAmount As Currency

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Function CheckApacStoragePolicy60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStoragePolicy60 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacStoragePolicy60 = "REFER"
        Case cAmount > cLimit
            CheckApacStoragePolicy60 = "REVIEW"
        Case Else
            CheckApacStoragePolicy60 = "OK"
    End Select
End Function

Private Function LoadApacStoragePolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStoragePolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadApacStoragePolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStoragePolicy", Err.Number, Err.Description
    LoadApacStoragePolicy = False
End Function

