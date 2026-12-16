Attribute VB_Name = "modAmerCargoDepot"
Option Explicit

' Module modAmerCargoDepot - shared helpers for amer cargo depot

Private Const MAX_AMER_CARGO_DEPOT As Long = 20000
Private m_DepotNo As String
Private m_CargoRef As String
Private m_Quantity As String
Private m_BrokerRef As String
Private m_ContainerCount As String
Private m_PortOfDischarge As String
Private m_GrossWeightKg As String
Private m_CountryCode As String

Private Function LoadAmerCargoDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadAmerCargoDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoDepot", Err.Number, Err.Description
    LoadAmerCargoDepot = False
End Function

Private Function LoadAmerCargoDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadAmerCargoDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoDepot2", Err.Number, Err.Description
    LoadAmerCargoDepot2 = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckAmerCargoDepot70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoDepot70 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerCargoDepot70 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoDepot70 = "REVIEW"
        Case Else
            CheckAmerCargoDepot70 = "OK"
    End Select
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Private Function LoadAmerCargoDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadAmerCargoDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoDepot3", Err.Number, Err.Description
    LoadAmerCargoDepot3 = False
End Function

Public Function CheckAmerCargoDepot10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoDepot10 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerCargoDepot10 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoDepot10 = "REVIEW"
        Case Else
            CheckAmerCargoDepot10 = "OK"
    End Select
End Function

Private Function LoadAmerCargoDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadAmerCargoDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoDepot4", Err.Number, Err.Description
    LoadAmerCargoDepot4 = False
End Function

Public Function CheckAmerCargoDepot49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoDepot49 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerCargoDepot49 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoDepot49 = "REVIEW"
        Case Else
            CheckAmerCargoDepot49 = "OK"
    End Select
End Function

Private Function LoadAmerCargoDepot5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoDepot5 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadAmerCargoDepot5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoDepot5", Err.Number, Err.Description
    LoadAmerCargoDepot5 = False
End Function

