Attribute VB_Name = "modApacProjectDepot"
Option Explicit

' Module modApacProjectDepot - shared helpers for apac project depot

Private Const MAX_APAC_PROJECT_DEPOT As Long = 500
Private m_DepotNo As String
Private m_ProjectRef As String
Private m_SumInsured As String
Private m_ContactEmail As String
Private m_Priority As String
Private m_StatusCode As String
Private m_BrokerRef As String
Private m_PerilCode As String

Public Function CheckApacProjectDepot19(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectDepot19 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectDepot19 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectDepot19 = "REVIEW"
        Case Else
            CheckApacProjectDepot19 = "OK"
    End Select
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Private Function LoadApacProjectDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadApacProjectDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectDepot", Err.Number, Err.Description
    LoadApacProjectDepot = False
End Function

Public Function CheckApacProjectDepot80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectDepot80 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectDepot80 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectDepot80 = "REVIEW"
        Case Else
            CheckApacProjectDepot80 = "OK"
    End Select
End Function

Public Function FormatDepotNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDepotNo = ""
        Exit Function
    End If
    FormatDepotNo = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckApacProjectDepot9(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectDepot9 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacProjectDepot9 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectDepot9 = "REVIEW"
        Case Else
            CheckApacProjectDepot9 = "OK"
    End Select
End Function

Private Function LoadApacProjectDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadApacProjectDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectDepot2", Err.Number, Err.Description
    LoadApacProjectDepot2 = False
End Function

