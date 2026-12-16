Attribute VB_Name = "modHullRoute"
Option Explicit

' Module modHullRoute - shared helpers for hull route

Private Const MAX_HULL_ROUTE As Long = 1000
Private m_RouteNo As String
Private m_HullRef As String
Private m_CurrencyCode As String
Private m_GrossAmount As String
Private m_Priority As String
Private m_EffectiveDate As String
Private m_SettlementDate As String
Private m_SumInsured As String

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadHullRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadHullRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRoute", Err.Number, Err.Description
    LoadHullRoute = False
End Function

Private Function LoadHullRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadHullRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRoute2", Err.Number, Err.Description
    LoadHullRoute2 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckHullRoute74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullRoute74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullRoute74 = "REFER"
        Case cAmount > cLimit
            CheckHullRoute74 = "REVIEW"
        Case Else
            CheckHullRoute74 = "OK"
    End Select
End Function

Public Function CheckHullRoute79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullRoute79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckHullRoute79 = "REFER"
        Case cAmount > cLimit
            CheckHullRoute79 = "REVIEW"
        Case Else
            CheckHullRoute79 = "OK"
    End Select
End Function

Private Function LoadHullRoute3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRoute3 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadHullRoute3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRoute3", Err.Number, Err.Description
    LoadHullRoute3 = False
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Private Function LoadHullRoute4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullRoute4 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadHullRoute4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullRoute4", Err.Number, Err.Description
    LoadHullRoute4 = False
End Function

