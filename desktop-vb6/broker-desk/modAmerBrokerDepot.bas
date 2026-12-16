Attribute VB_Name = "modAmerBrokerDepot"
Option Explicit

' Module modAmerBrokerDepot - shared helpers for amer broker depot

Private Const MAX_AMER_BROKER_DEPOT As Long = 20000
Private m_DepotNo As String
Private m_BrokerRef As String
Private m_PerilCode As String
Private m_Quantity As String
Private m_ApprovedFlag As String
Private m_PortOfLoading As String
Private m_NetAmount As String
Private m_DeductibleAmount As String

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckAmerBrokerDepot59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerDepot59 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerDepot59 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerDepot59 = "REVIEW"
        Case Else
            CheckAmerBrokerDepot59 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerBrokerDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerDepot", Err.Number, Err.Description
    LoadAmerBrokerDepot = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Private Function LoadAmerBrokerDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerBrokerDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerDepot2", Err.Number, Err.Description
    LoadAmerBrokerDepot2 = False
End Function

Public Function CheckAmerBrokerDepot33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerDepot33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerDepot33 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerDepot33 = "REVIEW"
        Case Else
            CheckAmerBrokerDepot33 = "OK"
    End Select
End Function

Public Function CheckAmerBrokerDepot96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerDepot96 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerBrokerDepot96 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerDepot96 = "REVIEW"
        Case Else
            CheckAmerBrokerDepot96 = "OK"
    End Select
End Function

Private Function LoadAmerBrokerDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadAmerBrokerDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerDepot3", Err.Number, Err.Description
    LoadAmerBrokerDepot3 = False
End Function

