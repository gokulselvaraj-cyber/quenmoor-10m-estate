Attribute VB_Name = "modEmeaOffshoreRetrocession"
Option Explicit

' Module modEmeaOffshoreRetrocession - shared helpers for emea offshore retrocession

Private Const MAX_EMEA_OFFSHORE_RETROC As Long = 1000
Private m_RetrocessionNo As String
Private m_OffshoreRef As String
Private m_SumInsured As String
Private m_Remarks As String
Private m_PortOfLoading As String
Private m_RatePct As String
Private m_GrossWeightKg As String
Private m_CountryCode As String

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckEmeaOffshoreRetrocession22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreRetrocession22 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshoreRetrocession22 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreRetrocession22 = "REVIEW"
        Case Else
            CheckEmeaOffshoreRetrocession22 = "OK"
    End Select
End Function

Private Function LoadEmeaOffshoreRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_OFFSHORE_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaOffshoreRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadEmeaOffshoreRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaOffshoreRetrocession", Err.Number, Err.Description
    LoadEmeaOffshoreRetrocession = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

