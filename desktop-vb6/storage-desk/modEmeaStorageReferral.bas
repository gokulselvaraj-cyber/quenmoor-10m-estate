Attribute VB_Name = "modEmeaStorageReferral"
Option Explicit

' Module modEmeaStorageReferral - shared helpers for emea storage referral

Private Const MAX_EMEA_STORAGE_REFERRA As Long = 500
Private m_ReferralNo As String
Private m_StorageRef As String
Private m_PortOfLoading As String
Private m_PortOfDischarge As String
Private m_CountryCode As String
Private m_ContactEmail As String
Private m_TreatyRef As String
Private m_SumInsured As String

Public Function CheckEmeaStorageReferral27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageReferral27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaStorageReferral27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageReferral27 = "REVIEW"
        Case Else
            CheckEmeaStorageReferral27 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaStorageReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageReferral", Err.Number, Err.Description
    LoadEmeaStorageReferral = False
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Public Function CheckEmeaStorageReferral76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageReferral76 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaStorageReferral76 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageReferral76 = "REVIEW"
        Case Else
            CheckEmeaStorageReferral76 = "OK"
    End Select
End Function

Private Function LoadEmeaStorageReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaStorageReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageReferral2", Err.Number, Err.Description
    LoadEmeaStorageReferral2 = False
End Function

Private Function LoadEmeaStorageReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaStorageReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageReferral3", Err.Number, Err.Description
    LoadEmeaStorageReferral3 = False
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaStorageReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadEmeaStorageReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageReferral4", Err.Number, Err.Description
    LoadEmeaStorageReferral4 = False
End Function

