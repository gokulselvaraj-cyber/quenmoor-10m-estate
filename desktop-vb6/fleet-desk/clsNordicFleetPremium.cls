VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicFleetPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_FleetRef As String
Private m_CreatedTs As Date
Private m_CreatedBy As String
Private m_PortOfDischarge As String
Private m_EffectiveDate As Date
Private m_Quantity As Long
Private m_ExpiryDate As Date
Private m_GrossAmount As Currency
Private m_ContainerCount As Long
Private m_CargoClass As String
Private m_ApprovedFlag As Boolean
Private m_ReserveAmount As Currency
Private m_Priority As Long

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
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

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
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

Public Function CheckNordicFleetPremium83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetPremium83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicFleetPremium83 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetPremium83 = "REVIEW"
        Case Else
            CheckNordicFleetPremium83 = "OK"
    End Select
End Function

Public Function CheckNordicFleetPremium95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetPremium95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicFleetPremium95 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetPremium95 = "REVIEW"
        Case Else
            CheckNordicFleetPremium95 = "OK"
    End Select
End Function

Private Function LoadNordicFleetPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadNordicFleetPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetPremium", Err.Number, Err.Description
    LoadNordicFleetPremium = False
End Function

Private Function LoadNordicFleetPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadNordicFleetPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetPremium2", Err.Number, Err.Description
    LoadNordicFleetPremium2 = False
End Function

Private Function LoadNordicFleetPremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetPremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadNordicFleetPremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetPremium3", Err.Number, Err.Description
    LoadNordicFleetPremium3 = False
End Function

