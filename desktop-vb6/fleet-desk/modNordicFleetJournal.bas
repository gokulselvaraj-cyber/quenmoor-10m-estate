Attribute VB_Name = "modNordicFleetJournal"
Option Explicit

' Module modNordicFleetJournal - shared helpers for nordic fleet journal

Private Const MAX_NORDIC_FLEET_JOURNAL As Long = 1000
Private m_JournalNo As String
Private m_FleetRef As String
Private m_BrokerRef As String
Private m_PortOfDischarge As String
Private m_Quantity As String
Private m_ExpiryDate As String
Private m_LienFlag As String
Private m_UpdatedTs As String

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge2 = ""
        Exit Function
    End If
    FormatPortOfDischarge2 = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetJournal70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetJournal70 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicFleetJournal70 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetJournal70 = "REVIEW"
        Case Else
            CheckNordicFleetJournal70 = "OK"
    End Select
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetJournal9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetJournal9 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicFleetJournal9 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetJournal9 = "REVIEW"
        Case Else
            CheckNordicFleetJournal9 = "OK"
    End Select
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatLienFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag2 = ""
        Exit Function
    End If
    FormatLienFlag2 = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetJournal73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetJournal73 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicFleetJournal73 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetJournal73 = "REVIEW"
        Case Else
            CheckNordicFleetJournal73 = "OK"
    End Select
End Function

