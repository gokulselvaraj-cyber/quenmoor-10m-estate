Attribute VB_Name = "modApacHullReferral"
Option Explicit

' Module modApacHullReferral - shared helpers for apac hull referral

Private Const MAX_APAC_HULL_REFERRAL As Long = 500
Private m_ReferralNo As String
Private m_HullRef As String
Private m_ContactEmail As String
Private m_CountryCode As String
Private m_PortOfLoading As String
Private m_InsuredName As String
Private m_BrokerRef As String
Private m_TreatyRef As String

Public Function CheckApacHullReferral43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacHullReferral43 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacHullReferral43 = "REFER"
        Case cAmount > cLimit
            CheckApacHullReferral43 = "REVIEW"
        Case Else
            CheckApacHullReferral43 = "OK"
    End Select
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckApacHullReferral55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullReferral55 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacHullReferral55 = "REFER"
        Case cAmount > cLimit
            CheckApacHullReferral55 = "REVIEW"
        Case Else
            CheckApacHullReferral55 = "OK"
    End Select
End Function

Public Function FormatHullRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef2 = ""
        Exit Function
    End If
    FormatHullRef2 = Trim$(CStr(v))
End Function

Public Function FormatHullRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef3 = ""
        Exit Function
    End If
    FormatHullRef3 = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacHullReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadApacHullReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullReferral", Err.Number, Err.Description
    LoadApacHullReferral = False
End Function

Public Function FormatHullRef4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef4 = ""
        Exit Function
    End If
    FormatHullRef4 = Trim$(CStr(v))
End Function

Public Function CheckApacHullReferral62(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullReferral62 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullReferral62 = "REFER"
        Case cAmount > cLimit
            CheckApacHullReferral62 = "REVIEW"
        Case Else
            CheckApacHullReferral62 = "OK"
    End Select
End Function

