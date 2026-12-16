Attribute VB_Name = "modNordicReinsuranceRoute"
Option Explicit

' Module modNordicReinsuranceRoute - shared helpers for nordic reinsurance route

Private Const MAX_NORDIC_REINSURANCE_R As Long = 1000
Private m_RouteNo As String
Private m_ReinsuranceRef As String
Private m_StatusCode As String
Private m_CancelledFlag As String
Private m_ReserveAmount As String
Private m_PortOfLoading As String
Private m_TreatyRef As String
Private m_RatePct As String

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Public Function CheckNordicReinsuranceRoute41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceRoute41 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceRoute41 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceRoute41 = "REVIEW"
        Case Else
            CheckNordicReinsuranceRoute41 = "OK"
    End Select
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicReinsuranceRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicReinsuranceRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRoute", Err.Number, Err.Description
    LoadNordicReinsuranceRoute = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatRouteNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo2 = ""
        Exit Function
    End If
    FormatRouteNo2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicReinsuranceRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRoute2", Err.Number, Err.Description
    LoadNordicReinsuranceRoute2 = False
End Function

Public Function CheckNordicReinsuranceRoute8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceRoute8 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsuranceRoute8 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceRoute8 = "REVIEW"
        Case Else
            CheckNordicReinsuranceRoute8 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Private Function LoadNordicReinsuranceRoute3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRoute3 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicReinsuranceRoute3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRoute3", Err.Number, Err.Description
    LoadNordicReinsuranceRoute3 = False
End Function

Private Function LoadNordicReinsuranceRoute4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRoute4 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicReinsuranceRoute4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRoute4", Err.Number, Err.Description
    LoadNordicReinsuranceRoute4 = False
End Function

Public Function CheckNordicReinsuranceRoute40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsuranceRoute40 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsuranceRoute40 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsuranceRoute40 = "REVIEW"
        Case Else
            CheckNordicReinsuranceRoute40 = "OK"
    End Select
End Function

Private Function LoadNordicReinsuranceRoute5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRoute5 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicReinsuranceRoute5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRoute5", Err.Number, Err.Description
    LoadNordicReinsuranceRoute5 = False
End Function

Private Function LoadNordicReinsuranceRoute6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsuranceRoute6 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicReinsuranceRoute6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsuranceRoute6", Err.Number, Err.Description
    LoadNordicReinsuranceRoute6 = False
End Function

