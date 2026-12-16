Attribute VB_Name = "modBrokerSlip"
Option Explicit

' Module modBrokerSlip - shared helpers for broker slip

Private Const MAX_BROKER_SLIP As Long = 500
Private m_SlipNo As String
Private m_BrokerRef As String
Private m_PortOfLoading As String
Private m_DeductibleAmount As String
Private m_ReserveAmount As String
Private m_PerilCode As String
Private m_StatusCode As String
Private m_VesselName As String

Public Function CheckBrokerSlip23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckBrokerSlip23 = "INVALID"
        Case cAmount > cLimit * 2
            CheckBrokerSlip23 = "REFER"
        Case cAmount > cLimit
            CheckBrokerSlip23 = "REVIEW"
        Case Else
            CheckBrokerSlip23 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadBrokerSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadBrokerSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerSlip", Err.Number, Err.Description
    LoadBrokerSlip = False
End Function

Private Function LoadBrokerSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadBrokerSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerSlip2", Err.Number, Err.Description
    LoadBrokerSlip2 = False
End Function

Private Function LoadBrokerSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadBrokerSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerSlip3", Err.Number, Err.Description
    LoadBrokerSlip3 = False
End Function

Public Function CheckBrokerSlip56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckBrokerSlip56 = "INVALID"
        Case cAmount > cLimit * 3
            CheckBrokerSlip56 = "REFER"
        Case cAmount > cLimit
            CheckBrokerSlip56 = "REVIEW"
        Case Else
            CheckBrokerSlip56 = "OK"
    End Select
End Function

Private Function LoadBrokerSlip4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerSlip4 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadBrokerSlip4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerSlip4", Err.Number, Err.Description
    LoadBrokerSlip4 = False
End Function

Private Function LoadBrokerSlip5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerSlip5 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadBrokerSlip5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerSlip5", Err.Number, Err.Description
    LoadBrokerSlip5 = False
End Function

