Attribute VB_Name = "modIberiaLiabilityRetrocession"
Option Explicit

' Module modIberiaLiabilityRetrocession - shared helpers for iberia liability retrocession

Private Const MAX_IBERIA_LIABILITY_RET As Long = 1000
Private m_RetrocessionNo As String
Private m_LiabilityRef As String
Private m_CancelledFlag As String
Private m_Priority As String
Private m_SumInsured As String
Private m_TaxAmount As String
Private m_TreatyRef As String
Private m_PortOfDischarge As String

Public Function CheckIberiaLiabilityRetrocession6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityRetrocession6 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityRetrocession6 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityRetrocession6 = "REVIEW"
        Case Else
            CheckIberiaLiabilityRetrocession6 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaLiabilityRetrocession84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityRetrocession84 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityRetrocession84 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityRetrocession84 = "REVIEW"
        Case Else
            CheckIberiaLiabilityRetrocession84 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadIberiaLiabilityRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityRetrocession", Err.Number, Err.Description
    LoadIberiaLiabilityRetrocession = False
End Function

Public Function CheckIberiaLiabilityRetrocession52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityRetrocession52 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityRetrocession52 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityRetrocession52 = "REVIEW"
        Case Else
            CheckIberiaLiabilityRetrocession52 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckIberiaLiabilityRetrocession8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityRetrocession8 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityRetrocession8 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityRetrocession8 = "REVIEW"
        Case Else
            CheckIberiaLiabilityRetrocession8 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs2 = ""
        Exit Function
    End If
    FormatUpdatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaLiabilityRetrocession94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityRetrocession94 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityRetrocession94 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityRetrocession94 = "REVIEW"
        Case Else
            CheckIberiaLiabilityRetrocession94 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadIberiaLiabilityRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityRetrocession2", Err.Number, Err.Description
    LoadIberiaLiabilityRetrocession2 = False
End Function

Private Function LoadIberiaLiabilityRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadIberiaLiabilityRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityRetrocession3", Err.Number, Err.Description
    LoadIberiaLiabilityRetrocession3 = False
End Function

