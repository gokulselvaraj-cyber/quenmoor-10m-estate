Attribute VB_Name = "modAmerLiabilityJournal"
Option Explicit

' Module modAmerLiabilityJournal - shared helpers for amer liability journal

Private Const MAX_AMER_LIABILITY_JOURN As Long = 1000
Private m_JournalNo As String
Private m_LiabilityRef As String
Private m_VoyageRef As String
Private m_Quantity As String
Private m_CancelledFlag As String
Private m_GrossWeightKg As String
Private m_PerilCode As String
Private m_Priority As String

Public Function CheckAmerLiabilityJournal88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityJournal88 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerLiabilityJournal88 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityJournal88 = "REVIEW"
        Case Else
            CheckAmerLiabilityJournal88 = "OK"
    End Select
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Private Function LoadAmerLiabilityJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerLiabilityJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityJournal", Err.Number, Err.Description
    LoadAmerLiabilityJournal = False
End Function

Public Function CheckAmerLiabilityJournal51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityJournal51 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerLiabilityJournal51 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityJournal51 = "REVIEW"
        Case Else
            CheckAmerLiabilityJournal51 = "OK"
    End Select
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Private Function LoadAmerLiabilityJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilityJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerLiabilityJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilityJournal2", Err.Number, Err.Description
    LoadAmerLiabilityJournal2 = False
End Function

Public Function CheckAmerLiabilityJournal68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilityJournal68 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerLiabilityJournal68 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilityJournal68 = "REVIEW"
        Case Else
            CheckAmerLiabilityJournal68 = "OK"
    End Select
End Function

