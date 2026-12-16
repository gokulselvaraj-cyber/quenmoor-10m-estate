Attribute VB_Name = "modEmeaBrokerRoute"
Option Explicit

' Module modEmeaBrokerRoute - shared helpers for emea broker route

Private Const MAX_EMEA_BROKER_ROUTE As Long = 20000
Private m_RouteNo As String
Private m_BrokerRef As String
Private m_ContainerCount As String
Private m_ContactEmail As String
Private m_StatusCode As String
Private m_EffectiveDate As String
Private m_Quantity As String
Private m_CreatedBy As String

Public Function CheckEmeaBrokerRoute74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerRoute74 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaBrokerRoute74 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerRoute74 = "REVIEW"
        Case Else
            CheckEmeaBrokerRoute74 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckEmeaBrokerRoute89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerRoute89 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaBrokerRoute89 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerRoute89 = "REVIEW"
        Case Else
            CheckEmeaBrokerRoute89 = "OK"
    End Select
End Function

Public Function CheckEmeaBrokerRoute22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerRoute22 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaBrokerRoute22 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerRoute22 = "REVIEW"
        Case Else
            CheckEmeaBrokerRoute22 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckEmeaBrokerRoute222(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerRoute222 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaBrokerRoute222 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerRoute222 = "REVIEW"
        Case Else
            CheckEmeaBrokerRoute222 = "OK"
    End Select
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

