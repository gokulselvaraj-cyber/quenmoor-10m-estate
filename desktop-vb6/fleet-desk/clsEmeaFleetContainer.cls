VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaFleetContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_FleetRef As String
Private m_PortOfLoading As String
Private m_VesselName As String
Private m_Priority As Long
Private m_SumInsured As Currency
Private m_LineCount As Long
Private m_GrossAmount As Currency
Private m_CurrencyCode As String

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Private Function LoadEmeaFleetContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaFleetContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetContainer", Err.Number, Err.Description
    LoadEmeaFleetContainer = False
End Function

Public Function CheckEmeaFleetContainer35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetContainer35 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetContainer35 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetContainer35 = "REVIEW"
        Case Else
            CheckEmeaFleetContainer35 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaFleetContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetContainer2", Err.Number, Err.Description
    LoadEmeaFleetContainer2 = False
End Function

Private Function LoadEmeaFleetContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadEmeaFleetContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetContainer3", Err.Number, Err.Description
    LoadEmeaFleetContainer3 = False
End Function

Public Function CheckEmeaFleetContainer21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetContainer21 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetContainer21 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetContainer21 = "REVIEW"
        Case Else
            CheckEmeaFleetContainer21 = "OK"
    End Select
End Function

Public Function CheckEmeaFleetContainer77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetContainer77 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaFleetContainer77 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetContainer77 = "REVIEW"
        Case Else
            CheckEmeaFleetContainer77 = "OK"
    End Select
End Function

