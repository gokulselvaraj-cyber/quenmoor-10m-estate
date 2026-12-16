Attribute VB_Name = "modEmeaFleetDepot"
Option Explicit

' Module modEmeaFleetDepot - shared helpers for emea fleet depot

Private Const MAX_EMEA_FLEET_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_FleetRef As String
Private m_StatusCode As String
Private m_VoyageRef As String
Private m_Quantity As String
Private m_GrossWeightKg As String
Private m_ExpiryDate As String
Private m_BrokerRef As String

Public Function CheckEmeaFleetDepot61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetDepot61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetDepot61 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetDepot61 = "REVIEW"
        Case Else
            CheckEmeaFleetDepot61 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetDepot", Err.Number, Err.Description
    LoadEmeaFleetDepot = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaFleetDepot84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetDepot84 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetDepot84 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetDepot84 = "REVIEW"
        Case Else
            CheckEmeaFleetDepot84 = "OK"
    End Select
End Function

Public Function FormatDepotNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo = ""
        Exit Function
    End If
    FormatDepotNo = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatDepotNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo2 = ""
        Exit Function
    End If
    FormatDepotNo2 = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaFleetDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetDepot2", Err.Number, Err.Description
    LoadEmeaFleetDepot2 = False
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadEmeaFleetDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadEmeaFleetDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetDepot3", Err.Number, Err.Description
    LoadEmeaFleetDepot3 = False
End Function

