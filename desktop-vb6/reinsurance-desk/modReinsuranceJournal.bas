Attribute VB_Name = "modReinsuranceJournal"
Option Explicit

' Module modReinsuranceJournal - shared helpers for reinsurance journal

Private Const MAX_REINSURANCE_JOURNAL As Long = 20000
Private m_JournalNo As String
Private m_ReinsuranceRef As String
Private m_UpdatedTs As String
Private m_DeductibleAmount As String
Private m_GrossAmount As String
Private m_TreatyRef As String
Private m_ContainerCount As String
Private m_EffectiveDate As String

Private Function LoadReinsuranceJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadReinsuranceJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceJournal", Err.Number, Err.Description
    LoadReinsuranceJournal = False
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Private Function LoadReinsuranceJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadReinsuranceJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceJournal2", Err.Number, Err.Description
    LoadReinsuranceJournal2 = False
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadReinsuranceJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadReinsuranceJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceJournal3", Err.Number, Err.Description
    LoadReinsuranceJournal3 = False
End Function

Public Function FormatNetAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount2 = ""
        Exit Function
    End If
    FormatNetAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef3 = ""
        Exit Function
    End If
    FormatTreatyRef3 = Trim$(CStr(v))
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Private Function LoadReinsuranceJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadReinsuranceJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceJournal4", Err.Number, Err.Description
    LoadReinsuranceJournal4 = False
End Function

Private Function LoadReinsuranceJournal5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceJournal5 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadReinsuranceJournal5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceJournal5", Err.Number, Err.Description
    LoadReinsuranceJournal5 = False
End Function

Public Function FormatInsuredName3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName3 = ""
        Exit Function
    End If
    FormatInsuredName3 = Trim$(CStr(v))
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadReinsuranceJournal6(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM REINSURANCE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadReinsuranceJournal6 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadReinsuranceJournal6 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadReinsuranceJournal6", Err.Number, Err.Description
    LoadReinsuranceJournal6 = False
End Function

Public Function CheckReinsuranceJournal71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckReinsuranceJournal71 = "INVALID"
        Case cAmount > cLimit * 2
            CheckReinsuranceJournal71 = "REFER"
        Case cAmount > cLimit
            CheckReinsuranceJournal71 = "REVIEW"
        Case Else
            CheckReinsuranceJournal71 = "OK"
    End Select
End Function

