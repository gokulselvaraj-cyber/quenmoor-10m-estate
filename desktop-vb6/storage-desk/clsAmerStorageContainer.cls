VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerStorageContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_StorageRef As String
Private m_NetAmount As Currency
Private m_GrossWeightKg As Currency
Private m_ApprovedFlag As Boolean
Private m_TreatyRef As String
Private m_Priority As Long
Private m_UpdatedTs As Date
Private m_ContainerCount As Long

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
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

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Private Function LoadAmerStorageContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerStorageContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageContainer", Err.Number, Err.Description
    LoadAmerStorageContainer = False
End Function

Public Function CheckAmerStorageContainer76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageContainer76 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageContainer76 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageContainer76 = "REVIEW"
        Case Else
            CheckAmerStorageContainer76 = "OK"
    End Select
End Function

Private Function LoadAmerStorageContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerStorageContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageContainer2", Err.Number, Err.Description
    LoadAmerStorageContainer2 = False
End Function

Private Function LoadAmerStorageContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerStorageContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageContainer3", Err.Number, Err.Description
    LoadAmerStorageContainer3 = False
End Function

Public Function CheckAmerStorageContainer88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageContainer88 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStorageContainer88 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageContainer88 = "REVIEW"
        Case Else
            CheckAmerStorageContainer88 = "OK"
    End Select
End Function

Private Function LoadAmerStorageContainer4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageContainer4 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadAmerStorageContainer4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageContainer4", Err.Number, Err.Description
    LoadAmerStorageContainer4 = False
End Function

