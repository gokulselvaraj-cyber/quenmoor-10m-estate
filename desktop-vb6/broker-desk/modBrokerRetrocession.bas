Attribute VB_Name = "modBrokerRetrocession"
Option Explicit

' Module modBrokerRetrocession - shared helpers for broker retrocession

Private Const MAX_BROKER_RETROCESSION As Long = 5000
Private m_RetrocessionNo As String
Private m_BrokerRef As String
Private m_SurveyorRef As String
Private m_SumInsured As String
Private m_ContactEmail As String
Private m_PerilCode As String
Private m_StatusCode As String
Private m_LineCount As String

Public Function CheckBrokerRetrocession65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckBrokerRetrocession65 = "INVALID"
        Case cAmount > cLimit * 5
            CheckBrokerRetrocession65 = "REFER"
        Case cAmount > cLimit
            CheckBrokerRetrocession65 = "REVIEW"
        Case Else
            CheckBrokerRetrocession65 = "OK"
    End Select
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function CheckBrokerRetrocession36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckBrokerRetrocession36 = "INVALID"
        Case cAmount > cLimit * 2
            CheckBrokerRetrocession36 = "REFER"
        Case cAmount > cLimit
            CheckBrokerRetrocession36 = "REVIEW"
        Case Else
            CheckBrokerRetrocession36 = "OK"
    End Select
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckBrokerRetrocession99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckBrokerRetrocession99 = "INVALID"
        Case cAmount > cLimit * 3
            CheckBrokerRetrocession99 = "REFER"
        Case cAmount > cLimit
            CheckBrokerRetrocession99 = "REVIEW"
        Case Else
            CheckBrokerRetrocession99 = "OK"
    End Select
End Function

Private Function LoadBrokerRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadBrokerRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerRetrocession", Err.Number, Err.Description
    LoadBrokerRetrocession = False
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Private Function LoadBrokerRetrocession2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerRetrocession2 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadBrokerRetrocession2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerRetrocession2", Err.Number, Err.Description
    LoadBrokerRetrocession2 = False
End Function

Private Function LoadBrokerRetrocession3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerRetrocession3 = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadBrokerRetrocession3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerRetrocession3", Err.Number, Err.Description
    LoadBrokerRetrocession3 = False
End Function

