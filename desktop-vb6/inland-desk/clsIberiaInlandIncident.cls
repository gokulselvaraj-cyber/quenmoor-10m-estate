VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaInlandIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_InlandRef As String
Private m_ApprovedFlag As Boolean
Private m_CreatedTs As Date
Private m_UpdatedTs As Date
Private m_LineCount As Long
Private m_CreatedBy As String
Private m_GrossAmount As Currency
Private m_LienFlag As Boolean
Private m_GrossWeightKg As Currency
Private m_VesselName As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Function CheckIberiaInlandIncident26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandIncident26 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandIncident26 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandIncident26 = "REVIEW"
        Case Else
            CheckIberiaInlandIncident26 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandIncident70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandIncident70 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandIncident70 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandIncident70 = "REVIEW"
        Case Else
            CheckIberiaInlandIncident70 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandIncident57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandIncident57 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandIncident57 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandIncident57 = "REVIEW"
        Case Else
            CheckIberiaInlandIncident57 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandIncident84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandIncident84 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaInlandIncident84 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandIncident84 = "REVIEW"
        Case Else
            CheckIberiaInlandIncident84 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandIncident94(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandIncident94 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandIncident94 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandIncident94 = "REVIEW"
        Case Else
            CheckIberiaInlandIncident94 = "OK"
    End Select
End Function

Private Function LoadIberiaInlandIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadIberiaInlandIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandIncident", Err.Number, Err.Description
    LoadIberiaInlandIncident = False
End Function

Public Function CheckIberiaInlandIncident43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandIncident43 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandIncident43 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandIncident43 = "REVIEW"
        Case Else
            CheckIberiaInlandIncident43 = "OK"
    End Select
End Function

