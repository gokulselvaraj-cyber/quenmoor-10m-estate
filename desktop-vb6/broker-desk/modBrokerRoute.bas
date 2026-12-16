Attribute VB_Name = "modBrokerRoute"
Option Explicit

' Module modBrokerRoute - shared helpers for broker route

Private Const MAX_BROKER_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_BrokerRef As String
Private m_LineCount As String
Private m_CargoClass As String
Private m_PortOfDischarge As String
Private m_PerilCode As String
Private m_SettlementDate As String
Private m_ContactEmail As String

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Private Function LoadBrokerRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadBrokerRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerRoute", Err.Number, Err.Description
    LoadBrokerRoute = False
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadBrokerRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadBrokerRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerRoute2", Err.Number, Err.Description
    LoadBrokerRoute2 = False
End Function

Public Function CheckBrokerRoute60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckBrokerRoute60 = "INVALID"
        Case cAmount > cLimit * 2
            CheckBrokerRoute60 = "REFER"
        Case cAmount > cLimit
            CheckBrokerRoute60 = "REVIEW"
        Case Else
            CheckBrokerRoute60 = "OK"
    End Select
End Function

