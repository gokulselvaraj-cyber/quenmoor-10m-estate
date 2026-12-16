Attribute VB_Name = "modApacStorageRoute"
Option Explicit

' Module modApacStorageRoute - shared helpers for apac storage route

Private Const MAX_APAC_STORAGE_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_StorageRef As String
Private m_CancelledFlag As String
Private m_ContainerCount As String
Private m_VesselName As String
Private m_CreatedBy As String
Private m_CurrencyCode As String
Private m_SettlementDate As String

Private Function LoadApacStorageRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadApacStorageRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageRoute", Err.Number, Err.Description
    LoadApacStorageRoute = False
End Function

Public Function CheckApacStorageRoute45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageRoute45 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageRoute45 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageRoute45 = "REVIEW"
        Case Else
            CheckApacStorageRoute45 = "OK"
    End Select
End Function

Private Function LoadApacStorageRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadApacStorageRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageRoute2", Err.Number, Err.Description
    LoadApacStorageRoute2 = False
End Function

Public Function CheckApacStorageRoute85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageRoute85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageRoute85 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageRoute85 = "REVIEW"
        Case Else
            CheckApacStorageRoute85 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

