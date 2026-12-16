Attribute VB_Name = "modEmeaTransitReferral"
Option Explicit

' Module modEmeaTransitReferral - shared helpers for emea transit referral

Private Const MAX_EMEA_TRANSIT_REFERRA As Long = 5000
Private m_ReferralNo As String
Private m_TransitRef As String
Private m_InsuredName As String
Private m_PortOfDischarge As String
Private m_StatusCode As String
Private m_CargoClass As String
Private m_ExpiryDate As String
Private m_EffectiveDate As String

Public Function CheckEmeaTransitReferral86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitReferral86 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaTransitReferral86 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitReferral86 = "REVIEW"
        Case Else
            CheckEmeaTransitReferral86 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaTransitReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaTransitReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitReferral", Err.Number, Err.Description
    LoadEmeaTransitReferral = False
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatNetAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount3 = ""
        Exit Function
    End If
    FormatNetAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaTransitReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaTransitReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitReferral2", Err.Number, Err.Description
    LoadEmeaTransitReferral2 = False
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatInsuredName3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName3 = ""
        Exit Function
    End If
    FormatInsuredName3 = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaTransitReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitReferral3", Err.Number, Err.Description
    LoadEmeaTransitReferral3 = False
End Function

Public Function FormatCurrencyCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode2 = ""
        Exit Function
    End If
    FormatCurrencyCode2 = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaTransitReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitReferral4", Err.Number, Err.Description
    LoadEmeaTransitReferral4 = False
End Function

