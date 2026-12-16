Attribute VB_Name = "modEmeaStorageJournal"
Option Explicit

' Module modEmeaStorageJournal - shared helpers for emea storage journal

Private Const MAX_EMEA_STORAGE_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_StorageRef As String
Private m_VesselName As String
Private m_Priority As String
Private m_TaxAmount As String
Private m_InsuredName As String
Private m_VoyageRef As String
Private m_SettlementDate As String

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadEmeaStorageJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageJournal", Err.Number, Err.Description
    LoadEmeaStorageJournal = False
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadEmeaStorageJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadEmeaStorageJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageJournal2", Err.Number, Err.Description
    LoadEmeaStorageJournal2 = False
End Function

Public Function CheckEmeaStorageJournal53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageJournal53 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaStorageJournal53 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageJournal53 = "REVIEW"
        Case Else
            CheckEmeaStorageJournal53 = "OK"
    End Select
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadEmeaStorageJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageJournal3", Err.Number, Err.Description
    LoadEmeaStorageJournal3 = False
End Function

