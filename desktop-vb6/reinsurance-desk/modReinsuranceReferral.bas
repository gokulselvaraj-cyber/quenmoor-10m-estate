Attribute VB_Name = "modReinsuranceReferral"
Option Explicit

' Module modReinsuranceReferral - shared helpers for reinsurance referral

Private Const MAX_REINSURANCE_REFERRAL As Long = 1000
Private m_ReferralNo As String
Private m_ReinsuranceRef As String
Private m_GrossAmount As String
Private m_StatusCode As String
Private m_SumInsured As String
Private m_LienFlag As String
Private m_SettlementDate As String
Private m_TreatyRef As String

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadReinsuranceReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadReinsuranceReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceReferral", Err.Number, Err.Description
    LoadReinsuranceReferral = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckReinsuranceReferral45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceReferral45 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceReferral45 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceReferral45 = "REVIEW"
        Case Else
            CheckReinsuranceReferral45 = "OK"
    End Select
End Function

Private Function LoadReinsuranceReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadReinsuranceReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceReferral2", Err.Number, Err.Description
    LoadReinsuranceReferral2 = False
End Function

Private Function LoadReinsuranceReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadReinsuranceReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceReferral3", Err.Number, Err.Description
    LoadReinsuranceReferral3 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReferralNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo = ""
        Exit Function
    End If
    FormatReferralNo = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReferralNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo2 = ""
        Exit Function
    End If
    FormatReferralNo2 = Trim$(CStr(v))
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Private Function LoadReinsuranceReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadReinsuranceReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceReferral4", Err.Number, Err.Description
    LoadReinsuranceReferral4 = False
End Function

Public Function FormatSettlementDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate2 = ""
        Exit Function
    End If
    FormatSettlementDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadReinsuranceReferral5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceReferral5 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadReinsuranceReferral5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceReferral5", Err.Number, Err.Description
    LoadReinsuranceReferral5 = False
End Function

Private Function LoadReinsuranceReferral6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceReferral6 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadReinsuranceReferral6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceReferral6", Err.Number, Err.Description
    LoadReinsuranceReferral6 = False
End Function

