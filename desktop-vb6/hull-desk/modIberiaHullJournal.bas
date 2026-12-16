Attribute VB_Name = "modIberiaHullJournal"
Option Explicit

' Module modIberiaHullJournal - shared helpers for iberia hull journal

Private Const MAX_IBERIA_HULL_JOURNAL As Long = 20000
Private m_JournalNo As String
Private m_HullRef As String
Private m_GrossWeightKg As String
Private m_TaxAmount As String
Private m_VoyageRef As String
Private m_PortOfDischarge As String
Private m_CreatedBy As String
Private m_PortOfLoading As String

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaHullJournal17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal17 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaHullJournal17 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal17 = "REVIEW"
        Case Else
            CheckIberiaHullJournal17 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg2 = ""
        Exit Function
    End If
    FormatGrossWeightKg2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckIberiaHullJournal45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal45 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullJournal45 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal45 = "REVIEW"
        Case Else
            CheckIberiaHullJournal45 = "OK"
    End Select
End Function

Public Function FormatExpiryDate3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate3 = ""
        Exit Function
    End If
    FormatExpiryDate3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadIberiaHullJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        LoadIberiaHullJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullJournal", Err.Number, Err.Description
    LoadIberiaHullJournal = False
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckIberiaHullJournal23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal23 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullJournal23 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal23 = "REVIEW"
        Case Else
            CheckIberiaHullJournal23 = "OK"
    End Select
End Function

Public Function CheckIberiaHullJournal4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal4 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullJournal4 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal4 = "REVIEW"
        Case Else
            CheckIberiaHullJournal4 = "OK"
    End Select
End Function

Public Function CheckIberiaHullJournal24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal24 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullJournal24 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal24 = "REVIEW"
        Case Else
            CheckIberiaHullJournal24 = "OK"
    End Select
End Function

Public Function CheckIberiaHullJournal76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal76 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullJournal76 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal76 = "REVIEW"
        Case Else
            CheckIberiaHullJournal76 = "OK"
    End Select
End Function

Public Function CheckIberiaHullJournal63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullJournal63 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullJournal63 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullJournal63 = "REVIEW"
        Case Else
            CheckIberiaHullJournal63 = "OK"
    End Select
End Function

Public Function FormatRemarks2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks2 = ""
        Exit Function
    End If
    FormatRemarks2 = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

