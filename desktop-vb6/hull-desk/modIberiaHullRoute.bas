Attribute VB_Name = "modIberiaHullRoute"
Option Explicit

' Module modIberiaHullRoute - shared helpers for iberia hull route

Private Const MAX_IBERIA_HULL_ROUTE As Long = 1000
Private m_RouteNo As String
Private m_HullRef As String
Private m_CreatedBy As String
Private m_VoyageRef As String
Private m_PortOfLoading As String
Private m_InsuredName As String
Private m_CreatedTs As String
Private m_CountryCode As String

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaHullRoute62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullRoute62 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullRoute62 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullRoute62 = "REVIEW"
        Case Else
            CheckIberiaHullRoute62 = "OK"
    End Select
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaHullRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadIberiaHullRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullRoute", Err.Number, Err.Description
    LoadIberiaHullRoute = False
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Private Function LoadIberiaHullRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadIberiaHullRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullRoute2", Err.Number, Err.Description
    LoadIberiaHullRoute2 = False
End Function

Private Function LoadIberiaHullRoute3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullRoute3 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadIberiaHullRoute3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullRoute3", Err.Number, Err.Description
    LoadIberiaHullRoute3 = False
End Function

Private Function LoadIberiaHullRoute4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullRoute4 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadIberiaHullRoute4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullRoute4", Err.Number, Err.Description
    LoadIberiaHullRoute4 = False
End Function

