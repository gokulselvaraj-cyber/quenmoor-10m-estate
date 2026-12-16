Attribute VB_Name = "modProjectRetrocession"
Option Explicit

' Module modProjectRetrocession - shared helpers for project retrocession

Private Const MAX_PROJECT_RETROCESSION As Long = 500
Private m_RetrocessionNo As String
Private m_ProjectRef As String
Private m_PerilCode As String
Private m_RatePct As String
Private m_CancelledFlag As String
Private m_ExpiryDate As String
Private m_PortOfLoading As String
Private m_VesselName As String

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckProjectRetrocession95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckProjectRetrocession95 = "INVALID"
        Case cAmount > cLimit * 2
            CheckProjectRetrocession95 = "REFER"
        Case cAmount > cLimit
            CheckProjectRetrocession95 = "REVIEW"
        Case Else
            CheckProjectRetrocession95 = "OK"
    End Select
End Function

Public Function CheckProjectRetrocession79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckProjectRetrocession79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckProjectRetrocession79 = "REFER"
        Case cAmount > cLimit
            CheckProjectRetrocession79 = "REVIEW"
        Case Else
            CheckProjectRetrocession79 = "OK"
    End Select
End Function

Public Function FormatRetrocessionNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRetrocessionNo = ""
        Exit Function
    End If
    FormatRetrocessionNo = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Private Function LoadProjectRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadProjectRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectRetrocession", Err.Number, Err.Description
    LoadProjectRetrocession = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function CheckProjectRetrocession36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckProjectRetrocession36 = "INVALID"
        Case cAmount > cLimit * 5
            CheckProjectRetrocession36 = "REFER"
        Case cAmount > cLimit
            CheckProjectRetrocession36 = "REVIEW"
        Case Else
            CheckProjectRetrocession36 = "OK"
    End Select
End Function

Public Function CheckProjectRetrocession35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckProjectRetrocession35 = "INVALID"
        Case cAmount > cLimit * 5
            CheckProjectRetrocession35 = "REFER"
        Case cAmount > cLimit
            CheckProjectRetrocession35 = "REVIEW"
        Case Else
            CheckProjectRetrocession35 = "OK"
    End Select
End Function

Public Function CheckProjectRetrocession45(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckProjectRetrocession45 = "INVALID"
        Case cAmount > cLimit * 2
            CheckProjectRetrocession45 = "REFER"
        Case cAmount > cLimit
            CheckProjectRetrocession45 = "REVIEW"
        Case Else
            CheckProjectRetrocession45 = "OK"
    End Select
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadProjectRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadProjectRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectRetrocession2", Err.Number, Err.Description
    LoadProjectRetrocession2 = False
End Function

Public Function CheckProjectRetrocession47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckProjectRetrocession47 = "INVALID"
        Case cAmount > cLimit * 5
            CheckProjectRetrocession47 = "REFER"
        Case cAmount > cLimit
            CheckProjectRetrocession47 = "REVIEW"
        Case Else
            CheckProjectRetrocession47 = "OK"
    End Select
End Function

