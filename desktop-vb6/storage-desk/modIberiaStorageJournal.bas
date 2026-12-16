Attribute VB_Name = "modIberiaStorageJournal"
Option Explicit

' Module modIberiaStorageJournal - shared helpers for iberia storage journal

Private Const MAX_IBERIA_STORAGE_JOURN As Long = 1000
Private m_JournalNo As String
Private m_StorageRef As String
Private m_NetAmount As String
Private m_CancelledFlag As String
Private m_VoyageRef As String
Private m_InsuredName As String
Private m_LienFlag As String
Private m_PerilCode As String

Public Function CheckIberiaStorageJournal91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageJournal91 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageJournal91 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageJournal91 = "REVIEW"
        Case Else
            CheckIberiaStorageJournal91 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageJournal42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageJournal42 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageJournal42 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageJournal42 = "REVIEW"
        Case Else
            CheckIberiaStorageJournal42 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageJournal12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageJournal12 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaStorageJournal12 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageJournal12 = "REVIEW"
        Case Else
            CheckIberiaStorageJournal12 = "OK"
    End Select
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaStorageJournal50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageJournal50 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaStorageJournal50 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageJournal50 = "REVIEW"
        Case Else
            CheckIberiaStorageJournal50 = "OK"
    End Select
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

