Attribute VB_Name = "modEmeaFleetReferral"
Option Explicit

' Module modEmeaFleetReferral - shared helpers for emea fleet referral

Private Const MAX_EMEA_FLEET_REFERRAL As Long = 500
Private m_ReferralNo As String
Private m_FleetRef As String
Private m_TreatyRef As String
Private m_CountryCode As String
Private m_ReserveAmount As String
Private m_GrossAmount As String
Private m_VesselName As String
Private m_RatePct As String

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Private Function LoadEmeaFleetReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaFleetReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetReferral", Err.Number, Err.Description
    LoadEmeaFleetReferral = False
End Function

Public Function CheckEmeaFleetReferral28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetReferral28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaFleetReferral28 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetReferral28 = "REVIEW"
        Case Else
            CheckEmeaFleetReferral28 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatReferralNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo = ""
        Exit Function
    End If
    FormatReferralNo = Trim$(CStr(v))
End Function

Private Function LoadEmeaFleetReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaFleetReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetReferral2", Err.Number, Err.Description
    LoadEmeaFleetReferral2 = False
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReferralNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo2 = ""
        Exit Function
    End If
    FormatReferralNo2 = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaFleetReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaFleetReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetReferral3", Err.Number, Err.Description
    LoadEmeaFleetReferral3 = False
End Function

Public Function FormatExpiryDate3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate3 = ""
        Exit Function
    End If
    FormatExpiryDate3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function FormatReferralNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo3 = ""
        Exit Function
    End If
    FormatReferralNo3 = Trim$(CStr(v))
End Function

Private Function LoadEmeaFleetReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_FLEET_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaFleetReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadEmeaFleetReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaFleetReferral4", Err.Number, Err.Description
    LoadEmeaFleetReferral4 = False
End Function

Public Function FormatExpiryDate4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate4 = ""
        Exit Function
    End If
    FormatExpiryDate4 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaFleetReferral79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaFleetReferral79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaFleetReferral79 = "REFER"
        Case cAmount > cLimit
            CheckEmeaFleetReferral79 = "REVIEW"
        Case Else
            CheckEmeaFleetReferral79 = "OK"
    End Select
End Function

