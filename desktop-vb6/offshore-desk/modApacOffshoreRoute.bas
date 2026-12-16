Attribute VB_Name = "modApacOffshoreRoute"
Option Explicit

' Module modApacOffshoreRoute - shared helpers for apac offshore route

Private Const MAX_APAC_OFFSHORE_ROUTE As Long = 1000
Private m_RouteNo As String
Private m_OffshoreRef As String
Private m_PortOfDischarge As String
Private m_BrokerRef As String
Private m_CountryCode As String
Private m_PerilCode As String
Private m_Priority As String
Private m_CancelledFlag As String

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Private Function LoadApacOffshoreRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacOffshoreRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreRoute", Err.Number, Err.Description
    LoadApacOffshoreRoute = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacOffshoreRoute94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreRoute94 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreRoute94 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreRoute94 = "REVIEW"
        Case Else
            CheckApacOffshoreRoute94 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreRoute29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreRoute29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacOffshoreRoute29 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreRoute29 = "REVIEW"
        Case Else
            CheckApacOffshoreRoute29 = "OK"
    End Select
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

