Attribute VB_Name = "modEmeaLiabilityReferral"
Option Explicit

' Module modEmeaLiabilityReferral - shared helpers for emea liability referral

Private Const MAX_EMEA_LIABILITY_REFER As Long = 1000
Private m_ReferralNo As String
Private m_LiabilityRef As String
Private m_InsuredName As String
Private m_ReserveAmount As String
Private m_ContainerCount As String
Private m_PortOfDischarge As String
Private m_SettlementDate As String
Private m_CancelledFlag As String

Public Function CheckEmeaLiabilityReferral57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityReferral57 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityReferral57 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityReferral57 = "REVIEW"
        Case Else
            CheckEmeaLiabilityReferral57 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityReferral27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityReferral27 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityReferral27 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityReferral27 = "REVIEW"
        Case Else
            CheckEmeaLiabilityReferral27 = "OK"
    End Select
End Function

Public Function CheckEmeaLiabilityReferral38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityReferral38 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaLiabilityReferral38 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityReferral38 = "REVIEW"
        Case Else
            CheckEmeaLiabilityReferral38 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckEmeaLiabilityReferral48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaLiabilityReferral48 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaLiabilityReferral48 = "REFER"
        Case cAmount > cLimit
            CheckEmeaLiabilityReferral48 = "REVIEW"
        Case Else
            CheckEmeaLiabilityReferral48 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs3 = ""
        Exit Function
    End If
    FormatUpdatedTs3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

