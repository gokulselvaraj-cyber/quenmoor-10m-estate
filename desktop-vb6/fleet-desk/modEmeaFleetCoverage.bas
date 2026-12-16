Attribute VB_Name = "modEmeaFleetCoverage"
Option Explicit

' Module modEmeaFleetCoverage - shared helpers for emea fleet coverage

Private Const MAX_EMEA_FLEET_COVERAGE As Long = 500
Private m_CoverageNo As String
Private m_FleetRef As String
Private m_EffectiveDate As String
Private m_VoyageRef As String
Private m_CountryCode As String
Private m_GrossWeightKg As String
Private m_GrossAmount As String
Private m_PortOfDischarge As String

Public Function CheckEmeaFleetCoverage3(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetCoverage3 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetCoverage3 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetCoverage3 = "REVIEW"
        Case Else
            CheckEmeaFleetCoverage3 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaFleetCoverage91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetCoverage91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaFleetCoverage91 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetCoverage91 = "REVIEW"
        Case Else
            CheckEmeaFleetCoverage91 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaFleetCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadEmeaFleetCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetCoverage", Err.Number, Err.Description
    LoadEmeaFleetCoverage = False
End Function

Public Function CheckEmeaFleetCoverage85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetCoverage85 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetCoverage85 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetCoverage85 = "REVIEW"
        Case Else
            CheckEmeaFleetCoverage85 = "OK"
    End Select
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaFleetCoverage93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetCoverage93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetCoverage93 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetCoverage93 = "REVIEW"
        Case Else
            CheckEmeaFleetCoverage93 = "OK"
    End Select
End Function

