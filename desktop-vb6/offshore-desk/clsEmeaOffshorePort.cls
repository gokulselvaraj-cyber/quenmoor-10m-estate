VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaOffshorePort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_OffshoreRef As String
Private m_CancelledFlag As Boolean
Private m_CreatedTs As Date
Private m_TreatyRef As String
Private m_VoyageRef As String
Private m_UpdatedTs As Date
Private m_CountryCode As String
Private m_ContainerCount As Long

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Function CheckEmeaOffshorePort59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshorePort59 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaOffshorePort59 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshorePort59 = "REVIEW"
        Case Else
            CheckEmeaOffshorePort59 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshorePort23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshorePort23 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshorePort23 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshorePort23 = "REVIEW"
        Case Else
            CheckEmeaOffshorePort23 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshorePort86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshorePort86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaOffshorePort86 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshorePort86 = "REVIEW"
        Case Else
            CheckEmeaOffshorePort86 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshorePort34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshorePort34 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshorePort34 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshorePort34 = "REVIEW"
        Case Else
            CheckEmeaOffshorePort34 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshorePort71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshorePort71 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshorePort71 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshorePort71 = "REVIEW"
        Case Else
            CheckEmeaOffshorePort71 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshorePort66(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshorePort66 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshorePort66 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshorePort66 = "REVIEW"
        Case Else
            CheckEmeaOffshorePort66 = "OK"
    End Select
End Function

Private Function LoadEmeaOffshorePort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_OFFSHORE_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaOffshorePort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadEmeaOffshorePort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaOffshorePort", Err.Number, Err.Description
    LoadEmeaOffshorePort = False
End Function

Private Function LoadEmeaOffshorePort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_OFFSHORE_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaOffshorePort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadEmeaOffshorePort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaOffshorePort2", Err.Number, Err.Description
    LoadEmeaOffshorePort2 = False
End Function

