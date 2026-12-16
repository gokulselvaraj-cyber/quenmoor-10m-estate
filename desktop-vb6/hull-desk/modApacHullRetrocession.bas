Attribute VB_Name = "modApacHullRetrocession"
Option Explicit

' Module modApacHullRetrocession - shared helpers for apac hull retrocession

Private Const MAX_APAC_HULL_RETROCESSI As Long = 5000
Private m_RetrocessionNo As String
Private m_HullRef As String
Private m_DeductibleAmount As String
Private m_ReserveAmount As String
Private m_ExpiryDate As String
Private m_CancelledFlag As String
Private m_PortOfLoading As String
Private m_Priority As String

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacHullRetrocession39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRetrocession39 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullRetrocession39 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRetrocession39 = "REVIEW"
        Case Else
            CheckApacHullRetrocession39 = "OK"
    End Select
End Function

Public Function CheckApacHullRetrocession74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRetrocession74 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullRetrocession74 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRetrocession74 = "REVIEW"
        Case Else
            CheckApacHullRetrocession74 = "OK"
    End Select
End Function

Public Function CheckApacHullRetrocession82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRetrocession82 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullRetrocession82 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRetrocession82 = "REVIEW"
        Case Else
            CheckApacHullRetrocession82 = "OK"
    End Select
End Function

Private Function LoadApacHullRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacHullRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullRetrocession", Err.Number, Err.Description
    LoadApacHullRetrocession = False
End Function

Public Function CheckApacHullRetrocession11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRetrocession11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacHullRetrocession11 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRetrocession11 = "REVIEW"
        Case Else
            CheckApacHullRetrocession11 = "OK"
    End Select
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatSettlementDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate2 = ""
        Exit Function
    End If
    FormatSettlementDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacHullRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadApacHullRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullRetrocession2", Err.Number, Err.Description
    LoadApacHullRetrocession2 = False
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckApacHullRetrocession83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRetrocession83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullRetrocession83 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRetrocession83 = "REVIEW"
        Case Else
            CheckApacHullRetrocession83 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function CheckApacHullRetrocession79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacHullRetrocession79 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacHullRetrocession79 = "REFER"
        Case cAmount > cLimit
            CheckApacHullRetrocession79 = "REVIEW"
        Case Else
            CheckApacHullRetrocession79 = "OK"
    End Select
End Function

