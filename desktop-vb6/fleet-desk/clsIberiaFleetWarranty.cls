VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaFleetWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_FleetRef As String
Private m_CreatedBy As String
Private m_ReserveAmount As Currency
Private m_PortOfDischarge As String
Private m_BrokerRef As String
Private m_GrossWeightKg As Currency
Private m_StatusCode As String
Private m_SettlementDate As Date

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Private Function LoadIberiaFleetWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadIberiaFleetWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetWarranty", Err.Number, Err.Description
    LoadIberiaFleetWarranty = False
End Function

Private Function LoadIberiaFleetWarranty2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetWarranty2 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadIberiaFleetWarranty2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetWarranty2", Err.Number, Err.Description
    LoadIberiaFleetWarranty2 = False
End Function

Public Function CheckIberiaFleetWarranty79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetWarranty79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaFleetWarranty79 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetWarranty79 = "REVIEW"
        Case Else
            CheckIberiaFleetWarranty79 = "OK"
    End Select
End Function

Private Function LoadIberiaFleetWarranty3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetWarranty3 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadIberiaFleetWarranty3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetWarranty3", Err.Number, Err.Description
    LoadIberiaFleetWarranty3 = False
End Function

Private Function LoadIberiaFleetWarranty4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetWarranty4 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadIberiaFleetWarranty4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetWarranty4", Err.Number, Err.Description
    LoadIberiaFleetWarranty4 = False
End Function

Private Function LoadIberiaFleetWarranty5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetWarranty5 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadIberiaFleetWarranty5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetWarranty5", Err.Number, Err.Description
    LoadIberiaFleetWarranty5 = False
End Function

