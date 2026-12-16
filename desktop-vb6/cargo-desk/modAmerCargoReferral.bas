Attribute VB_Name = "modAmerCargoReferral"
Option Explicit

' Module modAmerCargoReferral - shared helpers for amer cargo referral

Private Const MAX_AMER_CARGO_REFERRAL As Long = 1000
Private m_ReferralNo As String
Private m_CargoRef As String
Private m_Remarks As String
Private m_LienFlag As String
Private m_DeductibleAmount As String
Private m_RatePct As String
Private m_StatusCode As String
Private m_VoyageRef As String

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckAmerCargoReferral28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoReferral28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerCargoReferral28 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoReferral28 = "REVIEW"
        Case Else
            CheckAmerCargoReferral28 = "OK"
    End Select
End Function

Private Function LoadAmerCargoReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadAmerCargoReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoReferral", Err.Number, Err.Description
    LoadAmerCargoReferral = False
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerCargoReferral49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerCargoReferral49 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerCargoReferral49 = "REFER"
        Case cAmount > cLimit
            CheckAmerCargoReferral49 = "REVIEW"
        Case Else
            CheckAmerCargoReferral49 = "OK"
    End Select
End Function

Public Function FormatCountryCode2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode2 = ""
        Exit Function
    End If
    FormatCountryCode2 = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

