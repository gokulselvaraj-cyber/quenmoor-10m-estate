VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaStorageRecovery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_RecoveryNo As String
Private m_StorageRef As String
Private m_PerilCode As String
Private m_LienFlag As Boolean
Private m_DeductibleAmount As Currency
Private m_PortOfDischarge As String
Private m_UpdatedTs As Date
Private m_TreatyRef As String
Private m_ContactEmail As String
Private m_CreatedTs As Date

Public Property Get RecoveryNo() As String
    RecoveryNo = m_RecoveryNo
End Property

Public Property Let RecoveryNo(ByVal vNewValue As String)
    m_RecoveryNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Function CheckIberiaStorageRecovery16(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRecovery16 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageRecovery16 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRecovery16 = "REVIEW"
        Case Else
            CheckIberiaStorageRecovery16 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageRecovery58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRecovery58 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaStorageRecovery58 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRecovery58 = "REVIEW"
        Case Else
            CheckIberiaStorageRecovery58 = "OK"
    End Select
End Function

Private Function LoadIberiaStorageRecovery(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_STORAGE_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaStorageRecovery = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadIberiaStorageRecovery = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaStorageRecovery", Err.Number, Err.Description
    LoadIberiaStorageRecovery = False
End Function

Public Function CheckIberiaStorageRecovery93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRecovery93 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaStorageRecovery93 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRecovery93 = "REVIEW"
        Case Else
            CheckIberiaStorageRecovery93 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageRecovery41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRecovery41 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaStorageRecovery41 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRecovery41 = "REVIEW"
        Case Else
            CheckIberiaStorageRecovery41 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageRecovery96(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRecovery96 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaStorageRecovery96 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRecovery96 = "REVIEW"
        Case Else
            CheckIberiaStorageRecovery96 = "OK"
    End Select
End Function

Public Function CheckIberiaStorageRecovery98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaStorageRecovery98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaStorageRecovery98 = "REFER"
        Case cAmount > cLimit
            CheckIberiaStorageRecovery98 = "REVIEW"
        Case Else
            CheckIberiaStorageRecovery98 = "OK"
    End Select
End Function

