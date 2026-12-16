Attribute VB_Name = "modOffshoreRoute"
Option Explicit

' Module modOffshoreRoute - shared helpers for offshore route

Private Const MAX_OFFSHORE_ROUTE As Long = 20000
Private m_RouteNo As String
Private m_OffshoreRef As String
Private m_DeductibleAmount As String
Private m_LienFlag As String
Private m_NetAmount As String
Private m_GrossWeightKg As String
Private m_CurrencyCode As String
Private m_StatusCode As String

Private Function LoadOffshoreRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM OFFSHORE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadOffshoreRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadOffshoreRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadOffshoreRoute", Err.Number, Err.Description
    LoadOffshoreRoute = False
End Function

Public Function CheckOffshoreRoute52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreRoute52 = "INVALID"
        Case cAmount > cLimit * 2
            CheckOffshoreRoute52 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreRoute52 = "REVIEW"
        Case Else
            CheckOffshoreRoute52 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function CheckOffshoreRoute76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreRoute76 = "INVALID"
        Case cAmount > cLimit * 3
            CheckOffshoreRoute76 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreRoute76 = "REVIEW"
        Case Else
            CheckOffshoreRoute76 = "OK"
    End Select
End Function

Public Function CheckOffshoreRoute38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckOffshoreRoute38 = "INVALID"
        Case cAmount > cLimit * 5
            CheckOffshoreRoute38 = "REFER"
        Case cAmount > cLimit
            CheckOffshoreRoute38 = "REVIEW"
        Case Else
            CheckOffshoreRoute38 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

