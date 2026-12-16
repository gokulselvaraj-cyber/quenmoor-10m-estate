Attribute VB_Name = "modApacHullRoute"
Option Explicit

' Module modApacHullRoute - shared helpers for apac hull route

Private Const MAX_APAC_HULL_ROUTE As Long = 20000
Private m_RouteNo As String
Private m_HullRef As String
Private m_CountryCode As String
Private m_TaxAmount As String
Private m_SurveyorRef As String
Private m_GrossAmount As String
Private m_UpdatedTs As String
Private m_GrossWeightKg As String

Private Function LoadApacHullRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacHullRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullRoute", Err.Number, Err.Description
    LoadApacHullRoute = False
End Function

Private Function LoadApacHullRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacHullRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullRoute2", Err.Number, Err.Description
    LoadApacHullRoute2 = False
End Function

Public Function CheckApacHullRoute89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRoute89 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacHullRoute89 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRoute89 = "REVIEW"
        Case Else
            CheckApacHullRoute89 = "OK"
    End Select
End Function

Public Function CheckApacHullRoute31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRoute31 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullRoute31 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRoute31 = "REVIEW"
        Case Else
            CheckApacHullRoute31 = "OK"
    End Select
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

