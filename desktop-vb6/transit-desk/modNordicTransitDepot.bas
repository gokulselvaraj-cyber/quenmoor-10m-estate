Attribute VB_Name = "modNordicTransitDepot"
Option Explicit

' Module modNordicTransitDepot - shared helpers for nordic transit depot

Private Const MAX_NORDIC_TRANSIT_DEPOT As Long = 500
Private m_DepotNo As String
Private m_TransitRef As String
Private m_CancelledFlag As String
Private m_NetAmount As String
Private m_CargoClass As String
Private m_GrossWeightKg As String
Private m_Priority As String
Private m_Quantity As String

Public Function CheckNordicTransitDepot76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitDepot76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicTransitDepot76 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitDepot76 = "REVIEW"
        Case Else
            CheckNordicTransitDepot76 = "OK"
    End Select
End Function

Private Function LoadNordicTransitDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicTransitDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitDepot", Err.Number, Err.Description
    LoadNordicTransitDepot = False
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicTransitDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicTransitDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitDepot2", Err.Number, Err.Description
    LoadNordicTransitDepot2 = False
End Function

Private Function LoadNordicTransitDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicTransitDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitDepot3", Err.Number, Err.Description
    LoadNordicTransitDepot3 = False
End Function

Private Function LoadNordicTransitDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicTransitDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitDepot4", Err.Number, Err.Description
    LoadNordicTransitDepot4 = False
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitDepot96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitDepot96 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitDepot96 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitDepot96 = "REVIEW"
        Case Else
            CheckNordicTransitDepot96 = "OK"
    End Select
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatDepotNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo = ""
        Exit Function
    End If
    FormatDepotNo = Trim$(CStr(v))
End Function

Public Function CheckNordicTransitDepot73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitDepot73 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicTransitDepot73 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitDepot73 = "REVIEW"
        Case Else
            CheckNordicTransitDepot73 = "OK"
    End Select
End Function

Public Function CheckNordicTransitDepot87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitDepot87 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitDepot87 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitDepot87 = "REVIEW"
        Case Else
            CheckNordicTransitDepot87 = "OK"
    End Select
End Function

Public Function CheckNordicTransitDepot57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicTransitDepot57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicTransitDepot57 = "REFER"
        Case cAmount > cLimit
            CheckNordicTransitDepot57 = "REVIEW"
        Case Else
            CheckNordicTransitDepot57 = "OK"
    End Select
End Function

Private Function LoadNordicTransitDepot5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_TRANSIT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicTransitDepot5 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicTransitDepot5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicTransitDepot5", Err.Number, Err.Description
    LoadNordicTransitDepot5 = False
End Function

