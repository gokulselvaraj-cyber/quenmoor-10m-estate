Attribute VB_Name = "modIberiaMarineDepot"
Option Explicit

' Module modIberiaMarineDepot - shared helpers for iberia marine depot

Private Const MAX_IBERIA_MARINE_DEPOT As Long = 5000
Private m_DepotNo As String
Private m_MarineRef As String
Private m_Priority As String
Private m_GrossAmount As String
Private m_NetAmount As String
Private m_ContainerCount As String
Private m_PerilCode As String
Private m_CreatedTs As String

Private Function LoadIberiaMarineDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadIberiaMarineDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDepot", Err.Number, Err.Description
    LoadIberiaMarineDepot = False
End Function

Private Function LoadIberiaMarineDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadIberiaMarineDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDepot2", Err.Number, Err.Description
    LoadIberiaMarineDepot2 = False
End Function

Private Function LoadIberiaMarineDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadIberiaMarineDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDepot3", Err.Number, Err.Description
    LoadIberiaMarineDepot3 = False
End Function

Private Function LoadIberiaMarineDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadIberiaMarineDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDepot4", Err.Number, Err.Description
    LoadIberiaMarineDepot4 = False
End Function

Private Function LoadIberiaMarineDepot5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDepot5 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadIberiaMarineDepot5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDepot5", Err.Number, Err.Description
    LoadIberiaMarineDepot5 = False
End Function

Private Function LoadIberiaMarineDepot6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDepot6 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadIberiaMarineDepot6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDepot6", Err.Number, Err.Description
    LoadIberiaMarineDepot6 = False
End Function

