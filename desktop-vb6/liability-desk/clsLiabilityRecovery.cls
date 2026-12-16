VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsLiabilityRecovery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_RecoveryNo As String
Private m_LiabilityRef As String
Private m_PortOfLoading As String
Private m_EffectiveDate As Date
Private m_UpdatedTs As Date
Private m_ApprovedFlag As Boolean
Private m_DeductibleAmount As Currency
Private m_CreatedBy As String
Private m_Priority As Long

Public Property Get RecoveryNo() As String
    RecoveryNo = m_RecoveryNo
End Property

Public Property Let RecoveryNo(ByVal vNewValue As String)
    m_RecoveryNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Private Function LoadLiabilityRecovery(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRecovery = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadLiabilityRecovery = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRecovery", Err.Number, Err.Description
    LoadLiabilityRecovery = False
End Function

Private Function LoadLiabilityRecovery2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRecovery2 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadLiabilityRecovery2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRecovery2", Err.Number, Err.Description
    LoadLiabilityRecovery2 = False
End Function

Public Function CheckLiabilityRecovery89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityRecovery89 = "INVALID"
        Case cAmount > cLimit * 3
            CheckLiabilityRecovery89 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityRecovery89 = "REVIEW"
        Case Else
            CheckLiabilityRecovery89 = "OK"
    End Select
End Function

Public Function CheckLiabilityRecovery43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityRecovery43 = "INVALID"
        Case cAmount > cLimit * 5
            CheckLiabilityRecovery43 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityRecovery43 = "REVIEW"
        Case Else
            CheckLiabilityRecovery43 = "OK"
    End Select
End Function

Private Function LoadLiabilityRecovery3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityRecovery3 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadLiabilityRecovery3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityRecovery3", Err.Number, Err.Description
    LoadLiabilityRecovery3 = False
End Function

