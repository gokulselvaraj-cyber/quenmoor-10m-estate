VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerStorageRecovery"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_RecoveryNo As String
Private m_StorageRef As String
Private m_CreatedTs As Date
Private m_SurveyorRef As String
Private m_PerilCode As String
Private m_VesselName As String
Private m_EffectiveDate As Date
Private m_LineCount As Long
Private m_UpdatedTs As Date
Private m_TreatyRef As String
Private m_GrossAmount As Currency
Private m_PortOfDischarge As String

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

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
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

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Private Function LoadAmerStorageRecovery(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageRecovery = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadAmerStorageRecovery = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageRecovery", Err.Number, Err.Description
    LoadAmerStorageRecovery = False
End Function

Private Function LoadAmerStorageRecovery2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_RECOVERY WHERE RECOVERY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageRecovery2 = False
    Else
        m_RecoveryNo = rs.Fields("RECOVERY_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        LoadAmerStorageRecovery2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageRecovery2", Err.Number, Err.Description
    LoadAmerStorageRecovery2 = False
End Function

Public Function CheckAmerStorageRecovery97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageRecovery97 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStorageRecovery97 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageRecovery97 = "REVIEW"
        Case Else
            CheckAmerStorageRecovery97 = "OK"
    End Select
End Function

