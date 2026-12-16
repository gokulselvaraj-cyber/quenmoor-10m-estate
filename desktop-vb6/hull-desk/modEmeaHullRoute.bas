Attribute VB_Name = "modEmeaHullRoute"
Option Explicit

' Module modEmeaHullRoute - shared helpers for emea hull route

Private Const MAX_EMEA_HULL_ROUTE As Long = 500
Private m_RouteNo As String
Private m_HullRef As String
Private m_GrossAmount As String
Private m_ContainerCount As String
Private m_Remarks As String
Private m_CountryCode As String
Private m_InsuredName As String
Private m_RatePct As String

Private Function LoadEmeaHullRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaHullRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRoute", Err.Number, Err.Description
    LoadEmeaHullRoute = False
End Function

Private Function LoadEmeaHullRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaHullRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRoute2", Err.Number, Err.Description
    LoadEmeaHullRoute2 = False
End Function

Private Function LoadEmeaHullRoute3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRoute3 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaHullRoute3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRoute3", Err.Number, Err.Description
    LoadEmeaHullRoute3 = False
End Function

Private Function LoadEmeaHullRoute4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRoute4 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaHullRoute4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRoute4", Err.Number, Err.Description
    LoadEmeaHullRoute4 = False
End Function

Private Function LoadEmeaHullRoute5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRoute5 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaHullRoute5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRoute5", Err.Number, Err.Description
    LoadEmeaHullRoute5 = False
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckEmeaHullRoute39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaHullRoute39 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaHullRoute39 = "REFER"
        Case cAmount > cLimit
            CheckEmeaHullRoute39 = "REVIEW"
        Case Else
            CheckEmeaHullRoute39 = "OK"
    End Select
End Function

Private Function LoadEmeaHullRoute6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaHullRoute6 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaHullRoute6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaHullRoute6", Err.Number, Err.Description
    LoadEmeaHullRoute6 = False
End Function

