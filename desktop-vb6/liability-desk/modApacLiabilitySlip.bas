Attribute VB_Name = "modApacLiabilitySlip"
Option Explicit

' Module modApacLiabilitySlip - shared helpers for apac liability slip

Private Const MAX_APAC_LIABILITY_SLIP As Long = 20000
Private m_SlipNo As String
Private m_LiabilityRef As String
Private m_VoyageRef As String
Private m_CountryCode As String
Private m_NetAmount As String
Private m_EffectiveDate As String
Private m_CancelledFlag As String
Private m_StatusCode As String

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatContainerCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount2 = ""
        Exit Function
    End If
    FormatContainerCount2 = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatRatePct2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct2 = ""
        Exit Function
    End If
    FormatRatePct2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacLiabilitySlip20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacLiabilitySlip20 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacLiabilitySlip20 = "REFER"
        Case cAmount > cLimit
            CheckApacLiabilitySlip20 = "REVIEW"
        Case Else
            CheckApacLiabilitySlip20 = "OK"
    End Select
End Function

Public Function CheckApacLiabilitySlip55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacLiabilitySlip55 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacLiabilitySlip55 = "REFER"
        Case cAmount > cLimit
            CheckApacLiabilitySlip55 = "REVIEW"
        Case Else
            CheckApacLiabilitySlip55 = "OK"
    End Select
End Function

