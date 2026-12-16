Attribute VB_Name = "modNordicHullRoute"
Option Explicit

' Module modNordicHullRoute - shared helpers for nordic hull route

Private Const MAX_NORDIC_HULL_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_HullRef As String
Private m_SettlementDate As String
Private m_TaxAmount As String
Private m_SumInsured As String
Private m_Quantity As String
Private m_LienFlag As String
Private m_ContactEmail As String

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function CheckNordicHullRoute96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullRoute96 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullRoute96 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullRoute96 = "REVIEW"
        Case Else
            CheckNordicHullRoute96 = "OK"
    End Select
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicHullRoute92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullRoute92 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullRoute92 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullRoute92 = "REVIEW"
        Case Else
            CheckNordicHullRoute92 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicHullRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadNordicHullRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullRoute", Err.Number, Err.Description
    LoadNordicHullRoute = False
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicHullRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadNordicHullRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullRoute2", Err.Number, Err.Description
    LoadNordicHullRoute2 = False
End Function

