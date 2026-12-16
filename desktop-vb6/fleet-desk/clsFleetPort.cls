VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsFleetPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_FleetRef As String
Private m_ContactEmail As String
Private m_ExpiryDate As Date
Private m_PerilCode As String
Private m_VoyageRef As String
Private m_InsuredName As String
Private m_BrokerRef As String
Private m_GrossAmount As Currency

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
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

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Function CheckFleetPort23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckFleetPort23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckFleetPort23 = "REFER"
        Case cAmount > cLimit
            CheckFleetPort23 = "REVIEW"
        Case Else
            CheckFleetPort23 = "OK"
    End Select
End Function

Private Function LoadFleetPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadFleetPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetPort", Err.Number, Err.Description
    LoadFleetPort = False
End Function

Public Function CheckFleetPort69(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckFleetPort69 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetPort69 = "REFER"
        Case cAmount > cLimit
            CheckFleetPort69 = "REVIEW"
        Case Else
            CheckFleetPort69 = "OK"
    End Select
End Function

Public Function CheckFleetPort98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckFleetPort98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckFleetPort98 = "REFER"
        Case cAmount > cLimit
            CheckFleetPort98 = "REVIEW"
        Case Else
            CheckFleetPort98 = "OK"
    End Select
End Function

Private Function LoadFleetPort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetPort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadFleetPort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetPort2", Err.Number, Err.Description
    LoadFleetPort2 = False
End Function

Public Function CheckFleetPort64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckFleetPort64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckFleetPort64 = "REFER"
        Case cAmount > cLimit
            CheckFleetPort64 = "REVIEW"
        Case Else
            CheckFleetPort64 = "OK"
    End Select
End Function

