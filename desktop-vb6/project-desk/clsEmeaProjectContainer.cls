VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaProjectContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_ProjectRef As String
Private m_Priority As Long
Private m_CreatedTs As Date
Private m_ExpiryDate As Date
Private m_NetAmount As Currency
Private m_CreatedBy As String
Private m_ReserveAmount As Currency
Private m_DeductibleAmount As Currency

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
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

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Function CheckEmeaProjectContainer23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectContainer23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaProjectContainer23 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectContainer23 = "REVIEW"
        Case Else
            CheckEmeaProjectContainer23 = "OK"
    End Select
End Function

Private Function LoadEmeaProjectContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaProjectContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectContainer", Err.Number, Err.Description
    LoadEmeaProjectContainer = False
End Function

Private Function LoadEmeaProjectContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaProjectContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectContainer2", Err.Number, Err.Description
    LoadEmeaProjectContainer2 = False
End Function

Public Function CheckEmeaProjectContainer42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectContainer42 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaProjectContainer42 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectContainer42 = "REVIEW"
        Case Else
            CheckEmeaProjectContainer42 = "OK"
    End Select
End Function

Private Function LoadEmeaProjectContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaProjectContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectContainer3", Err.Number, Err.Description
    LoadEmeaProjectContainer3 = False
End Function

Private Function LoadEmeaProjectContainer4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectContainer4 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaProjectContainer4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectContainer4", Err.Number, Err.Description
    LoadEmeaProjectContainer4 = False
End Function

