Attribute VB_Name = "modAmerLiabilityRoute"
Option Explicit

' Module modAmerLiabilityRoute - shared helpers for amer liability route

Private Const MAX_AMER_LIABILITY_ROUTE As Long = 20000
Private m_RouteNo As String
Private m_LiabilityRef As String
Private m_NetAmount As String
Private m_StatusCode As String
Private m_PortOfLoading As String
Private m_PerilCode As String
Private m_ContactEmail As String
Private m_ReserveAmount As String

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Private Function LoadAmerLiabilityRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadAmerLiabilityRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityRoute", Err.Number, Err.Description
    LoadAmerLiabilityRoute = False
End Function

Public Function CheckAmerLiabilityRoute86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityRoute86 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerLiabilityRoute86 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityRoute86 = "REVIEW"
        Case Else
            CheckAmerLiabilityRoute86 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function CheckAmerLiabilityRoute57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityRoute57 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerLiabilityRoute57 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityRoute57 = "REVIEW"
        Case Else
            CheckAmerLiabilityRoute57 = "OK"
    End Select
End Function

