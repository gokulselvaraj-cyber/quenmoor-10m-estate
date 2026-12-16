Attribute VB_Name = "modCargoReferral"
Option Explicit

' Module modCargoReferral - shared helpers for cargo referral

Private Const MAX_CARGO_REFERRAL As Long = 20000
Private m_ReferralNo As String
Private m_CargoRef As String
Private m_Priority As String
Private m_Remarks As String
Private m_UpdatedTs As String
Private m_InsuredName As String
Private m_ApprovedFlag As String
Private m_LienFlag As String

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Private Function LoadCargoReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadCargoReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoReferral", Err.Number, Err.Description
    LoadCargoReferral = False
End Function

Public Function FormatPriority2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority2 = ""
        Exit Function
    End If
    FormatPriority2 = Trim$(CStr(v))
End Function

Public Function CheckCargoReferral11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckCargoReferral11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckCargoReferral11 = "REFER"
        Case cAmount > cLimit
            CheckCargoReferral11 = "REVIEW"
        Case Else
            CheckCargoReferral11 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadCargoReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadCargoReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoReferral2", Err.Number, Err.Description
    LoadCargoReferral2 = False
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckCargoReferral1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckCargoReferral1 = "INVALID"
        Case cAmount > cLimit * 3
            CheckCargoReferral1 = "REFER"
        Case cAmount > cLimit
            CheckCargoReferral1 = "REVIEW"
        Case Else
            CheckCargoReferral1 = "OK"
    End Select
End Function

Private Function LoadCargoReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadCargoReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoReferral3", Err.Number, Err.Description
    LoadCargoReferral3 = False
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Private Function LoadCargoReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadCargoReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoReferral4", Err.Number, Err.Description
    LoadCargoReferral4 = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

