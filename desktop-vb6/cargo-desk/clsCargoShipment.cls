VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsCargoShipment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ShipmentNo As String
Private m_CargoRef As String
Private m_LienFlag As Boolean
Private m_CreatedBy As String
Private m_ReserveAmount As Currency
Private m_ContainerCount As Long
Private m_Priority As Long
Private m_SurveyorRef As String
Private m_SettlementDate As Date
Private m_Remarks As String

Public Property Get ShipmentNo() As String
    ShipmentNo = m_ShipmentNo
End Property

Public Property Let ShipmentNo(ByVal vNewValue As String)
    m_ShipmentNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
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

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Function CheckCargoShipment38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckCargoShipment38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoShipment38 = "REFER"
        Case cAmount > cLimit
            CheckCargoShipment38 = "REVIEW"
        Case Else
            CheckCargoShipment38 = "OK"
    End Select
End Function

Public Function CheckCargoShipment83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckCargoShipment83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoShipment83 = "REFER"
        Case cAmount > cLimit
            CheckCargoShipment83 = "REVIEW"
        Case Else
            CheckCargoShipment83 = "OK"
    End Select
End Function

Public Function CheckCargoShipment56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckCargoShipment56 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoShipment56 = "REFER"
        Case cAmount > cLimit
            CheckCargoShipment56 = "REVIEW"
        Case Else
            CheckCargoShipment56 = "OK"
    End Select
End Function

Public Function CheckCargoShipment21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckCargoShipment21 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoShipment21 = "REFER"
        Case cAmount > cLimit
            CheckCargoShipment21 = "REVIEW"
        Case Else
            CheckCargoShipment21 = "OK"
    End Select
End Function

Public Function CheckCargoShipment97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckCargoShipment97 = "INVALID"
        Case cAmount > cLimit * 2
            CheckCargoShipment97 = "REFER"
        Case cAmount > cLimit
            CheckCargoShipment97 = "REVIEW"
        Case Else
            CheckCargoShipment97 = "OK"
    End Select
End Function

Public Function CheckCargoShipment89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckCargoShipment89 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoShipment89 = "REFER"
        Case cAmount > cLimit
            CheckCargoShipment89 = "REVIEW"
        Case Else
            CheckCargoShipment89 = "OK"
    End Select
End Function

Private Function LoadCargoShipment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_SHIPMENT WHERE SHIPMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoShipment = False
    Else
        m_ShipmentNo = rs.Fields("SHIPMENT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadCargoShipment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoShipment", Err.Number, Err.Description
    LoadCargoShipment = False
End Function

