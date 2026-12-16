Attribute VB_Name = "modEmeaReinsuranceRoute"
Option Explicit

' Module modEmeaReinsuranceRoute - shared helpers for emea reinsurance route

Private Const MAX_EMEA_REINSURANCE_ROU As Long = 5000
Private m_RouteNo As String
Private m_ReinsuranceRef As String
Private m_SettlementDate As String
Private m_TaxAmount As String
Private m_GrossWeightKg As String
Private m_CreatedBy As String
Private m_EffectiveDate As String
Private m_SurveyorRef As String

Public Function CheckEmeaReinsuranceRoute47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceRoute47 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaReinsuranceRoute47 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceRoute47 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceRoute47 = "OK"
    End Select
End Function

Public Function CheckEmeaReinsuranceRoute93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceRoute93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaReinsuranceRoute93 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceRoute93 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceRoute93 = "OK"
    End Select
End Function

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Private Function LoadEmeaReinsuranceRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_REINSURANCE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaReinsuranceRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadEmeaReinsuranceRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaReinsuranceRoute", Err.Number, Err.Description
    LoadEmeaReinsuranceRoute = False
End Function

Public Function CheckEmeaReinsuranceRoute60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceRoute60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaReinsuranceRoute60 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceRoute60 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceRoute60 = "OK"
    End Select
End Function

Public Function CheckEmeaReinsuranceRoute36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaReinsuranceRoute36 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaReinsuranceRoute36 = "REFER"
        Case cAmount > cLimit
            CheckEmeaReinsuranceRoute36 = "REVIEW"
        Case Else
            CheckEmeaReinsuranceRoute36 = "OK"
    End Select
End Function

