Attribute VB_Name = "modGulfProjectRoute"
Option Explicit

' Module modGulfProjectRoute - shared helpers for gulf project route

Private Const MAX_GULF_PROJECT_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_ProjectRef As String
Private m_NetAmount As String
Private m_BrokerRef As String
Private m_GrossAmount As String
Private m_Priority As String
Private m_SettlementDate As String
Private m_GrossWeightKg As String

Private Function LoadGulfProjectRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfProjectRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadGulfProjectRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfProjectRoute", Err.Number, Err.Description
    LoadGulfProjectRoute = False
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckGulfProjectRoute46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfProjectRoute46 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfProjectRoute46 = "REFER"
        Case cAmount > cLimit
            CheckGulfProjectRoute46 = "REVIEW"
        Case Else
            CheckGulfProjectRoute46 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadGulfProjectRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_PROJECT_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfProjectRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadGulfProjectRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfProjectRoute2", Err.Number, Err.Description
    LoadGulfProjectRoute2 = False
End Function

