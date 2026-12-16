VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacFleetShipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ShipmentNo As String
Private m_FleetRef As String
Private m_LienFlag As Boolean
Private m_CountryCode As String
Private m_CreatedTs As Date
Private m_Priority As Long
Private m_UpdatedTs As Date
Private m_DeductibleAmount As Currency
Private m_VesselName As String
Private m_PortOfLoading As String
Private m_SumInsured As Currency

Public Property Get ShipmentNo() As String
    ShipmentNo = m_ShipmentNo
End Property

Public Property Let ShipmentNo(ByVal vNewValue As String)
    m_ShipmentNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Private Function LoadApacFleetShipment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetShipment = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetShipment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetShipment", Err.Number, Err.Description
    LoadApacFleetShipment = False
End Function

Public Function CheckApacFleetShipment64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetShipment64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacFleetShipment64 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetShipment64 = "REVIEW"
        Case Else
            CheckApacFleetShipment64 = "OK"
    End Select
End Function

Public Function CheckApacFleetShipment56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetShipment56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetShipment56 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetShipment56 = "REVIEW"
        Case Else
            CheckApacFleetShipment56 = "OK"
    End Select
End Function

Public Function CheckApacFleetShipment21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetShipment21 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetShipment21 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetShipment21 = "REVIEW"
        Case Else
            CheckApacFleetShipment21 = "OK"
    End Select
End Function

Private Function LoadApacFleetShipment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetShipment2 = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetShipment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetShipment2", Err.Number, Err.Description
    LoadApacFleetShipment2 = False
End Function

Public Function CheckApacFleetShipment53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacFleetShipment53 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacFleetShipment53 = "REFER"
        Case cAmount > cLimit
            CheckApacFleetShipment53 = "REVIEW"
        Case Else
            CheckApacFleetShipment53 = "OK"
    End Select
End Function

Private Function LoadApacFleetShipment3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_FLEET_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacFleetShipment3 = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacFleetShipment3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacFleetShipment3", Err.Number, Err.Description
    LoadApacFleetShipment3 = False
End Function

