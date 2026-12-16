VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaHullLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_HullRef As String
Private m_GrossWeightKg As Currency
Private m_ExpiryDate As Date
Private m_InsuredName As String
Private m_ContactEmail As String
Private m_VoyageRef As String
Private m_BrokerRef As String
Private m_SettlementDate As Date

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Function CheckEmeaHullLineslip84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip84 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullLineslip84 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip84 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip84 = "OK"
    End Select
End Function

Public Function CheckEmeaHullLineslip42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip42 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullLineslip42 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip42 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip42 = "OK"
    End Select
End Function

Public Function CheckEmeaHullLineslip66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip66 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaHullLineslip66 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip66 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip66 = "OK"
    End Select
End Function

Public Function CheckEmeaHullLineslip83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip83 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullLineslip83 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip83 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip83 = "OK"
    End Select
End Function

Private Function LoadEmeaHullLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaHullLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullLineslip", Err.Number, Err.Description
    LoadEmeaHullLineslip = False
End Function

Public Function CheckEmeaHullLineslip11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullLineslip11 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip11 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip11 = "OK"
    End Select
End Function

Private Function LoadEmeaHullLineslip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullLineslip2 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaHullLineslip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullLineslip2", Err.Number, Err.Description
    LoadEmeaHullLineslip2 = False
End Function

Public Function CheckEmeaHullLineslip97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip97 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullLineslip97 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip97 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip97 = "OK"
    End Select
End Function

Public Function CheckEmeaHullLineslip80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullLineslip80 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaHullLineslip80 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullLineslip80 = "REVIEW"
        Case Else
            CheckEmeaHullLineslip80 = "OK"
    End Select
End Function

