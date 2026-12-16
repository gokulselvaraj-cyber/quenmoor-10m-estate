VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacBrokerRecovery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_RecoveryNo As String
Private m_BrokerRef As String
Private m_ApprovedFlag As Boolean
Private m_Priority As Long
Private m_SettlementDate As Date
Private m_DeductibleAmount As Currency
Private m_TreatyRef As String
Private m_NetAmount As Currency
Private m_Quantity As Long

Public Property Get RecoveryNo() As String
    RecoveryNo = m_RecoveryNo
End Property

Public Property Let RecoveryNo(ByVal vNewValue As String)
    m_RecoveryNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Private Function LoadApacBrokerRecovery(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerRecovery = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacBrokerRecovery = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerRecovery", Err.Number, Err.Description
    LoadApacBrokerRecovery = False
End Function

Public Function CheckApacBrokerRecovery92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacBrokerRecovery92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacBrokerRecovery92 = "REFER"
        Case cAmount > cLimit
            CheckApacBrokerRecovery92 = "REVIEW"
        Case Else
            CheckApacBrokerRecovery92 = "OK"
    End Select
End Function

Private Function LoadApacBrokerRecovery2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerRecovery2 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacBrokerRecovery2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerRecovery2", Err.Number, Err.Description
    LoadApacBrokerRecovery2 = False
End Function

Private Function LoadApacBrokerRecovery3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_BROKER_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacBrokerRecovery3 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadApacBrokerRecovery3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacBrokerRecovery3", Err.Number, Err.Description
    LoadApacBrokerRecovery3 = False
End Function

