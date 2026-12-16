Attribute VB_Name = "modApacBrokerRetrocession"
Option Explicit

' Module modApacBrokerRetrocession - shared helpers for apac broker retrocession

Private Const MAX_APAC_BROKER_RETROCES As Long = 1000
Private m_RetrocessionNo As String
Private m_BrokerRef As String
Private m_PortOfLoading As String
Private m_CancelledFlag As String
Private m_ReserveAmount As String
Private m_InsuredName As String
Private m_UpdatedTs As String
Private m_PerilCode As String

Public Function CheckApacBrokerRetrocession2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerRetrocession2 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacBrokerRetrocession2 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerRetrocession2 = "REVIEW"
        Case Else
            CheckApacBrokerRetrocession2 = "OK"
    End Select
End Function

Private Function LoadApacBrokerRetrocession(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_RETROCESSION WHERE RETROCESSION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerRetrocession = False
    Else
        m_RetrocessionNo = rs.Fields("RETROCESSION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadApacBrokerRetrocession = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerRetrocession", Err.Number, Err.Description
    LoadApacBrokerRetrocession = False
End Function

Public Function CheckApacBrokerRetrocession5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerRetrocession5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacBrokerRetrocession5 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerRetrocession5 = "REVIEW"
        Case Else
            CheckApacBrokerRetrocession5 = "OK"
    End Select
End Function

Public Function CheckApacBrokerRetrocession52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerRetrocession52 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacBrokerRetrocession52 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerRetrocession52 = "REVIEW"
        Case Else
            CheckApacBrokerRetrocession52 = "OK"
    End Select
End Function

Public Function CheckApacBrokerRetrocession95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerRetrocession95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacBrokerRetrocession95 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerRetrocession95 = "REVIEW"
        Case Else
            CheckApacBrokerRetrocession95 = "OK"
    End Select
End Function

Public Function CheckApacBrokerRetrocession82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerRetrocession82 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacBrokerRetrocession82 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerRetrocession82 = "REVIEW"
        Case Else
            CheckApacBrokerRetrocession82 = "OK"
    End Select
End Function

