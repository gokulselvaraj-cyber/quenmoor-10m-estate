VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaLiabilityShipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ShipmentNo As String
Private m_LiabilityRef As String
Private m_VoyageRef As String
Private m_GrossAmount As Currency
Private m_CargoClass As String
Private m_ExpiryDate As Date
Private m_GrossWeightKg As Currency
Private m_RatePct As Currency
Private m_PortOfLoading As String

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

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Private Function LoadEmeaLiabilityShipment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityShipment = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaLiabilityShipment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityShipment", Err.Number, Err.Description
    LoadEmeaLiabilityShipment = False
End Function

Private Function LoadEmeaLiabilityShipment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityShipment2 = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaLiabilityShipment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityShipment2", Err.Number, Err.Description
    LoadEmeaLiabilityShipment2 = False
End Function

Public Function CheckEmeaLiabilityShipment59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityShipment59 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityShipment59 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityShipment59 = "REVIEW"
        Case Else
            CheckEmeaLiabilityShipment59 = "OK"
    End Select
End Function

Private Function LoadEmeaLiabilityShipment3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_LIABILITY_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaLiabilityShipment3 = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaLiabilityShipment3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaLiabilityShipment3", Err.Number, Err.Description
    LoadEmeaLiabilityShipment3 = False
End Function

