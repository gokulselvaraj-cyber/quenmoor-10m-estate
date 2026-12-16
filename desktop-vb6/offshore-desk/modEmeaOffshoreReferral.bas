Attribute VB_Name = "modEmeaOffshoreReferral"
Option Explicit

' Module modEmeaOffshoreReferral - shared helpers for emea offshore referral

Private Const MAX_EMEA_OFFSHORE_REFERR As Long = 20000
Private m_ReferralNo As String
Private m_OffshoreRef As String
Private m_LienFlag As String
Private m_GrossAmount As String
Private m_SurveyorRef As String
Private m_ContactEmail As String
Private m_CountryCode As String
Private m_CreatedBy As String

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaOffshoreReferral33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreReferral33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaOffshoreReferral33 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreReferral33 = "REVIEW"
        Case Else
            CheckEmeaOffshoreReferral33 = "OK"
    End Select
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckEmeaOffshoreReferral40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreReferral40 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshoreReferral40 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreReferral40 = "REVIEW"
        Case Else
            CheckEmeaOffshoreReferral40 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatReferralNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo = ""
        Exit Function
    End If
    FormatReferralNo = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckEmeaOffshoreReferral83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreReferral83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaOffshoreReferral83 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreReferral83 = "REVIEW"
        Case Else
            CheckEmeaOffshoreReferral83 = "OK"
    End Select
End Function

Public Function CheckEmeaOffshoreReferral97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaOffshoreReferral97 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaOffshoreReferral97 = "REFER"
        Case cAmount > cLimit
            CheckEmeaOffshoreReferral97 = "REVIEW"
        Case Else
            CheckEmeaOffshoreReferral97 = "OK"
    End Select
End Function

