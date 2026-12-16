Attribute VB_Name = "modApacOffshoreJournal"
Option Explicit

' Module modApacOffshoreJournal - shared helpers for apac offshore journal

Private Const MAX_APAC_OFFSHORE_JOURNA As Long = 500
Private m_JournalNo As String
Private m_OffshoreRef As String
Private m_ContainerCount As String
Private m_VesselName As String
Private m_LienFlag As String
Private m_InsuredName As String
Private m_EffectiveDate As String
Private m_CountryCode As String

Public Function FormatJournalNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo = ""
        Exit Function
    End If
    FormatJournalNo = Trim$(CStr(v))
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatJournalNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo2 = ""
        Exit Function
    End If
    FormatJournalNo2 = Trim$(CStr(v))
End Function

Public Function CheckApacOffshoreJournal46(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreJournal46 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreJournal46 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreJournal46 = "REVIEW"
        Case Else
            CheckApacOffshoreJournal46 = "OK"
    End Select
End Function

Private Function LoadApacOffshoreJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacOffshoreJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreJournal", Err.Number, Err.Description
    LoadApacOffshoreJournal = False
End Function

Private Function LoadApacOffshoreJournal2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreJournal2 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacOffshoreJournal2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreJournal2", Err.Number, Err.Description
    LoadApacOffshoreJournal2 = False
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacOffshoreJournal88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreJournal88 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreJournal88 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreJournal88 = "REVIEW"
        Case Else
            CheckApacOffshoreJournal88 = "OK"
    End Select
End Function

Public Function CheckApacOffshoreJournal57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreJournal57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreJournal57 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreJournal57 = "REVIEW"
        Case Else
            CheckApacOffshoreJournal57 = "OK"
    End Select
End Function

Public Function FormatJournalNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo3 = ""
        Exit Function
    End If
    FormatJournalNo3 = Trim$(CStr(v))
End Function

Public Function FormatJournalNo4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo4 = ""
        Exit Function
    End If
    FormatJournalNo4 = Trim$(CStr(v))
End Function

Private Function LoadApacOffshoreJournal3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreJournal3 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacOffshoreJournal3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreJournal3", Err.Number, Err.Description
    LoadApacOffshoreJournal3 = False
End Function

Private Function LoadApacOffshoreJournal4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreJournal4 = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacOffshoreJournal4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreJournal4", Err.Number, Err.Description
    LoadApacOffshoreJournal4 = False
End Function

Public Function CheckApacOffshoreJournal12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreJournal12 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreJournal12 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreJournal12 = "REVIEW"
        Case Else
            CheckApacOffshoreJournal12 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate2 = ""
        Exit Function
    End If
    FormatEffectiveDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatJournalNo5(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatJournalNo5 = ""
        Exit Function
    End If
    FormatJournalNo5 = Trim$(CStr(v))
End Function

Public Function CheckApacOffshoreJournal882(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreJournal882 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreJournal882 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreJournal882 = "REVIEW"
        Case Else
            CheckApacOffshoreJournal882 = "OK"
    End Select
End Function

