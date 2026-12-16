VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaHullShipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ShipmentNo As String
Private m_HullRef As String
Private m_CurrencyCode As String
Private m_CreatedTs As Date
Private m_InsuredName As String
Private m_DeductibleAmount As Currency
Private m_ExpiryDate As Date
Private m_ReserveAmount As Currency
Private m_Priority As Long
Private m_GrossAmount As Currency
Private m_VoyageRef As String
Private m_UpdatedTs As Date
Private m_SettlementDate As Date
Private m_VesselName As String

Public Property Get ShipmentNo() As String
    ShipmentNo = m_ShipmentNo
End Property

Public Property Let ShipmentNo(ByVal vNewValue As String)
    m_ShipmentNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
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

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Function CheckIberiaHullShipment51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullShipment51 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullShipment51 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullShipment51 = "REVIEW"
        Case Else
            CheckIberiaHullShipment51 = "OK"
    End Select
End Function

Public Function CheckIberiaHullShipment96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullShipment96 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullShipment96 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullShipment96 = "REVIEW"
        Case Else
            CheckIberiaHullShipment96 = "OK"
    End Select
End Function

Private Function LoadIberiaHullShipment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullShipment = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadIberiaHullShipment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullShipment", Err.Number, Err.Description
    LoadIberiaHullShipment = False
End Function

