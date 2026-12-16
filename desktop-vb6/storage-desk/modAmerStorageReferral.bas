Attribute VB_Name = "modAmerStorageReferral"
Option Explicit

' Module modAmerStorageReferral - shared helpers for amer storage referral

Private Const MAX_AMER_STORAGE_REFERRA As Long = 20000
Private m_ReferralNo As String
Private m_StorageRef As String
Private m_SettlementDate As String
Private m_PortOfLoading As String
Private m_PortOfDischarge As String
Private m_UpdatedTs As String
Private m_CountryCode As String
Private m_ReserveAmount As String

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerStorageReferral23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageReferral23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageReferral23 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageReferral23 = "REVIEW"
        Case Else
            CheckAmerStorageReferral23 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Private Function LoadAmerStorageReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadAmerStorageReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageReferral", Err.Number, Err.Description
    LoadAmerStorageReferral = False
End Function

Private Function LoadAmerStorageReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadAmerStorageReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageReferral2", Err.Number, Err.Description
    LoadAmerStorageReferral2 = False
End Function

