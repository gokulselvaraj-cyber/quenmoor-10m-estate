Attribute VB_Name = "modAmerStorageJournal"
Option Explicit

' Module modAmerStorageJournal - shared helpers for amer storage journal

Private Const MAX_AMER_STORAGE_JOURNAL As Long = 1000
Private m_JournalNo As String
Private m_StorageRef As String
Private m_GrossWeightKg As String
Private m_SumInsured As String
Private m_LienFlag As String
Private m_CreatedBy As String
Private m_Priority As String
Private m_EffectiveDate As String

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function CheckAmerStorageJournal46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageJournal46 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageJournal46 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageJournal46 = "REVIEW"
        Case Else
            CheckAmerStorageJournal46 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckAmerStorageJournal41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageJournal41 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageJournal41 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageJournal41 = "REVIEW"
        Case Else
            CheckAmerStorageJournal41 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatEffectiveDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate2 = ""
        Exit Function
    End If
    FormatEffectiveDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerStorageJournal50(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageJournal50 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageJournal50 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageJournal50 = "REVIEW"
        Case Else
            CheckAmerStorageJournal50 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

