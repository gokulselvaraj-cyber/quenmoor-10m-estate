Attribute VB_Name = "modNordicBrokerReferral"
Option Explicit

' Module modNordicBrokerReferral - shared helpers for nordic broker referral

Private Const MAX_NORDIC_BROKER_REFERR As Long = 5000
Private m_ReferralNo As String
Private m_BrokerRef As String
Private m_NetAmount As String
Private m_GrossWeightKg As String
Private m_CountryCode As String
Private m_Quantity As String
Private m_StatusCode As String
Private m_RatePct As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckNordicBrokerReferral74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerReferral74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicBrokerReferral74 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerReferral74 = "REVIEW"
        Case Else
            CheckNordicBrokerReferral74 = "OK"
    End Select
End Function

Private Function LoadNordicBrokerReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicBrokerReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerReferral", Err.Number, Err.Description
    LoadNordicBrokerReferral = False
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Private Function LoadNordicBrokerReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicBrokerReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerReferral2", Err.Number, Err.Description
    LoadNordicBrokerReferral2 = False
End Function

Public Function CheckNordicBrokerReferral24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerReferral24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicBrokerReferral24 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerReferral24 = "REVIEW"
        Case Else
            CheckNordicBrokerReferral24 = "OK"
    End Select
End Function

Private Function LoadNordicBrokerReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicBrokerReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerReferral3", Err.Number, Err.Description
    LoadNordicBrokerReferral3 = False
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicBrokerReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicBrokerReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerReferral4", Err.Number, Err.Description
    LoadNordicBrokerReferral4 = False
End Function

Private Function LoadNordicBrokerReferral5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerReferral5 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        LoadNordicBrokerReferral5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerReferral5", Err.Number, Err.Description
    LoadNordicBrokerReferral5 = False
End Function

