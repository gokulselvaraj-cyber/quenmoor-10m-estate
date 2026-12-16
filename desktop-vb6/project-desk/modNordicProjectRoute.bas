Attribute VB_Name = "modNordicProjectRoute"
Option Explicit

' Module modNordicProjectRoute - shared helpers for nordic project route

Private Const MAX_NORDIC_PROJECT_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_ProjectRef As String
Private m_VoyageRef As String
Private m_InsuredName As String
Private m_LineCount As String
Private m_SettlementDate As String
Private m_LienFlag As String
Private m_TaxAmount As String

Private Function LoadNordicProjectRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicProjectRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectRoute", Err.Number, Err.Description
    LoadNordicProjectRoute = False
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicProjectRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectRoute2", Err.Number, Err.Description
    LoadNordicProjectRoute2 = False
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function CheckNordicProjectRoute3(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectRoute3 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectRoute3 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectRoute3 = "REVIEW"
        Case Else
            CheckNordicProjectRoute3 = "OK"
    End Select
End Function

Private Function LoadNordicProjectRoute3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectRoute3 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicProjectRoute3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectRoute3", Err.Number, Err.Description
    LoadNordicProjectRoute3 = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicProjectRoute4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectRoute4 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicProjectRoute4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectRoute4", Err.Number, Err.Description
    LoadNordicProjectRoute4 = False
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Private Function LoadNordicProjectRoute5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectRoute5 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicProjectRoute5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectRoute5", Err.Number, Err.Description
    LoadNordicProjectRoute5 = False
End Function

