Attribute VB_Name = "modApacCargoRoute"
Option Explicit

' Module modApacCargoRoute - shared helpers for apac cargo route

Private Const MAX_APAC_CARGO_ROUTE As Long = 500
Private m_RouteNo As String
Private m_CargoRef As String
Private m_GrossAmount As String
Private m_Quantity As String
Private m_Priority As String
Private m_ApprovedFlag As String
Private m_SumInsured As String
Private m_RatePct As String

Private Function LoadApacCargoRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoRoute", Err.Number, Err.Description
    LoadApacCargoRoute = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Public Function FormatCargoRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef2 = ""
        Exit Function
    End If
    FormatCargoRef2 = Trim$(CStr(v))
End Function

Public Function FormatRatePct2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct2 = ""
        Exit Function
    End If
    FormatRatePct2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCargoRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef3 = ""
        Exit Function
    End If
    FormatCargoRef3 = Trim$(CStr(v))
End Function

Private Function LoadApacCargoRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadApacCargoRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoRoute2", Err.Number, Err.Description
    LoadApacCargoRoute2 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

