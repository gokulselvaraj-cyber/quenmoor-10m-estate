Attribute VB_Name = "modHullReferral"
Option Explicit

' Module modHullReferral - shared helpers for hull referral

Private Const MAX_HULL_REFERRAL As Long = 1000
Private m_ReferralNo As String
Private m_HullRef As String
Private m_StatusCode As String
Private m_BrokerRef As String
Private m_SumInsured As String
Private m_CargoClass As String
Private m_GrossAmount As String
Private m_ReserveAmount As String

Public Function CheckHullReferral20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckHullReferral20 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullReferral20 = "REFER"
        Case cAmount > cLimit
            CheckHullReferral20 = "REVIEW"
        Case Else
            CheckHullReferral20 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckHullReferral19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullReferral19 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullReferral19 = "REFER"
        Case cAmount > cLimit
            CheckHullReferral19 = "REVIEW"
        Case Else
            CheckHullReferral19 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Public Function CheckHullReferral12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullReferral12 = "INVALID"
        Case cAmount > cLimit * 2
            CheckHullReferral12 = "REFER"
        Case cAmount > cLimit
            CheckHullReferral12 = "REVIEW"
        Case Else
            CheckHullReferral12 = "OK"
    End Select
End Function

