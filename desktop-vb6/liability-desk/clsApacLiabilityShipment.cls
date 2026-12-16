VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacLiabilityShipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ShipmentNo As String
Private m_LiabilityRef As String
Private m_ContactEmail As String
Private m_StatusCode As String
Private m_CargoClass As String
Private m_BrokerRef As String
Private m_PortOfDischarge As String
Private m_RatePct As Currency
Private m_ContainerCount As Long
Private m_GrossWeightKg As Currency

Public Property Get ShipmentNo() As String
    ShipmentNo = m_ShipmentNo
End Property

Public Property Let ShipmentNo(ByVal vNewValue As String)
    m_ShipmentNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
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

Private Function LoadApacLiabilityShipment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityShipment = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacLiabilityShipment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityShipment", Err.Number, Err.Description
    LoadApacLiabilityShipment = False
End Function

Private Function LoadApacLiabilityShipment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityShipment2 = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacLiabilityShipment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityShipment2", Err.Number, Err.Description
    LoadApacLiabilityShipment2 = False
End Function

