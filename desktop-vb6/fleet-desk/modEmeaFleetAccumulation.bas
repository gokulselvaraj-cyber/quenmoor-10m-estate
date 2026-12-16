Attribute VB_Name = "modEmeaFleetAccumulation"
Option Explicit

' Module modEmeaFleetAccumulation - shared helpers for emea fleet accumulation

Private Const MAX_EMEA_FLEET_ACCUMULAT As Long = 500
Private m_AccumulationNo As String
Private m_FleetRef As String
Private m_VesselName As String
Private m_Quantity As String
Private m_SurveyorRef As String
Private m_ExpiryDate As String
Private m_TreatyRef As String
Private m_RatePct As String

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaFleetAccumulation7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetAccumulation7 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetAccumulation7 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetAccumulation7 = "REVIEW"
        Case Else
            CheckEmeaFleetAccumulation7 = "OK"
    End Select
End Function

Private Function LoadEmeaFleetAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaFleetAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetAccumulation", Err.Number, Err.Description
    LoadEmeaFleetAccumulation = False
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function CheckEmeaFleetAccumulation98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetAccumulation98 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetAccumulation98 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetAccumulation98 = "REVIEW"
        Case Else
            CheckEmeaFleetAccumulation98 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

