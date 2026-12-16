VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicInlandRecovery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_RecoveryNo As String
Private m_InlandRef As String
Private m_SettlementDate As Date
Private m_StatusCode As String
Private m_PortOfLoading As String
Private m_CargoClass As String
Private m_LienFlag As Boolean
Private m_CreatedBy As String
Private m_RatePct As Currency

Public Property Get RecoveryNo() As String
    RecoveryNo = m_RecoveryNo
End Property

Public Property Let RecoveryNo(ByVal vNewValue As String)
    m_RecoveryNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Function CheckNordicInlandRecovery89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRecovery89 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicInlandRecovery89 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRecovery89 = "REVIEW"
        Case Else
            CheckNordicInlandRecovery89 = "OK"
    End Select
End Function

Private Function LoadNordicInlandRecovery(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRecovery = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadNordicInlandRecovery = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRecovery", Err.Number, Err.Description
    LoadNordicInlandRecovery = False
End Function

Private Function LoadNordicInlandRecovery2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRecovery2 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadNordicInlandRecovery2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRecovery2", Err.Number, Err.Description
    LoadNordicInlandRecovery2 = False
End Function

Public Function CheckNordicInlandRecovery10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRecovery10 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandRecovery10 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRecovery10 = "REVIEW"
        Case Else
            CheckNordicInlandRecovery10 = "OK"
    End Select
End Function

Private Function LoadNordicInlandRecovery3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRecovery3 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadNordicInlandRecovery3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRecovery3", Err.Number, Err.Description
    LoadNordicInlandRecovery3 = False
End Function

Public Function CheckNordicInlandRecovery75(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRecovery75 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicInlandRecovery75 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRecovery75 = "REVIEW"
        Case Else
            CheckNordicInlandRecovery75 = "OK"
    End Select
End Function

Private Function LoadNordicInlandRecovery4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandRecovery4 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadNordicInlandRecovery4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandRecovery4", Err.Number, Err.Description
    LoadNordicInlandRecovery4 = False
End Function

Public Function CheckNordicInlandRecovery14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicInlandRecovery14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicInlandRecovery14 = "REFER"
        Case cAmount > cLimit
            CheckNordicInlandRecovery14 = "REVIEW"
        Case Else
            CheckNordicInlandRecovery14 = "OK"
    End Select
End Function

