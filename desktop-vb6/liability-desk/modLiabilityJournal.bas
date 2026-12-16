Attribute VB_Name = "modLiabilityJournal"
Option Explicit

' Module modLiabilityJournal - shared helpers for liability journal

Private Const MAX_LIABILITY_JOURNAL As Long = 5000
Private m_JournalNo As String
Private m_LiabilityRef As String
Private m_ExpiryDate As String
Private m_VesselName As String
Private m_NetAmount As String
Private m_ContactEmail As String
Private m_CancelledFlag As String
Private m_TreatyRef As String

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckLiabilityJournal90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityJournal90 = "INVALID"
        Case cAmount > cLimit * 5
            CheckLiabilityJournal90 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityJournal90 = "REVIEW"
        Case Else
            CheckLiabilityJournal90 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function CheckLiabilityJournal23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityJournal23 = "INVALID"
        Case cAmount > cLimit * 3
            CheckLiabilityJournal23 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityJournal23 = "REVIEW"
        Case Else
            CheckLiabilityJournal23 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Private Function LoadLiabilityJournal(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_JOURNAL WHERE JOURNAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityJournal = False
    Else
        m_JournalNo = rs.Fields("JOURNAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadLiabilityJournal = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityJournal", Err.Number, Err.Description
    LoadLiabilityJournal = False
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckLiabilityJournal54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityJournal54 = "INVALID"
        Case cAmount > cLimit * 5
            CheckLiabilityJournal54 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityJournal54 = "REVIEW"
        Case Else
            CheckLiabilityJournal54 = "OK"
    End Select
End Function

