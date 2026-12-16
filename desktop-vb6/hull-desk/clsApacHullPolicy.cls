VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacHullPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_HullRef As String
Private m_GrossAmount As Currency
Private m_VesselName As String
Private m_VoyageRef As String
Private m_CountryCode As String
Private m_TreatyRef As String
Private m_Quantity As Long
Private m_SettlementDate As Date

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Function CheckApacHullPolicy93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacHullPolicy93 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacHullPolicy93 = "REFER"
        Case cAmount > cLimit
            CheckApacHullPolicy93 = "REVIEW"
        Case Else
            CheckApacHullPolicy93 = "OK"
    End Select
End Function

Private Function LoadApacHullPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadApacHullPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullPolicy", Err.Number, Err.Description
    LoadApacHullPolicy = False
End Function

Private Function LoadApacHullPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadApacHullPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullPolicy2", Err.Number, Err.Description
    LoadApacHullPolicy2 = False
End Function

Public Function CheckApacHullPolicy40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacHullPolicy40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullPolicy40 = "REFER"
        Case cAmount > cLimit
            CheckApacHullPolicy40 = "REVIEW"
        Case Else
            CheckApacHullPolicy40 = "OK"
    End Select
End Function

Private Function LoadApacHullPolicy3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullPolicy3 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadApacHullPolicy3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullPolicy3", Err.Number, Err.Description
    LoadApacHullPolicy3 = False
End Function

