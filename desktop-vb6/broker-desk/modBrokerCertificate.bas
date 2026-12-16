Attribute VB_Name = "modBrokerCertificate"
Option Explicit

' Module modBrokerCertificate - shared helpers for broker certificate

Private Const MAX_BROKER_CERTIFICATE As Long = 20000
Private m_CertificateNo As String
Private m_BrokerRef As String
Private m_ContactEmail As String
Private m_Remarks As String
Private m_ExpiryDate As String
Private m_VoyageRef As String
Private m_LienFlag As String
Private m_StatusCode As String

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckBrokerCertificate64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckBrokerCertificate64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckBrokerCertificate64 = "REFER"
        Case cAmount > cLimit
            CheckBrokerCertificate64 = "REVIEW"
        Case Else
            CheckBrokerCertificate64 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function CheckBrokerCertificate95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckBrokerCertificate95 = "INVALID"
        Case cAmount > cLimit * 2
            CheckBrokerCertificate95 = "REFER"
        Case cAmount > cLimit
            CheckBrokerCertificate95 = "REVIEW"
        Case Else
            CheckBrokerCertificate95 = "OK"
    End Select
End Function

Public Function CheckBrokerCertificate2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckBrokerCertificate2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckBrokerCertificate2 = "REFER"
        Case cAmount > cLimit
            CheckBrokerCertificate2 = "REVIEW"
        Case Else
            CheckBrokerCertificate2 = "OK"
    End Select
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

