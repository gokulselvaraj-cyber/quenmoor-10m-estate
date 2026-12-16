VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsFleetPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_FleetRef As String
Private m_Remarks As String
Private m_ApprovedFlag As Boolean
Private m_CountryCode As String
Private m_VesselName As String
Private m_GrossAmount As Currency
Private m_CreatedTs As Date
Private m_TaxAmount As Currency
Private m_SumInsured As Currency
Private m_ReserveAmount As Currency
Private m_LineCount As Long

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get FleetRef() As String
    FleetRef = m_FleetRef
End Property

Public Property Let FleetRef(ByVal vNewValue As String)
    m_FleetRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Private Function LoadFleetPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadFleetPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetPolicy", Err.Number, Err.Description
    LoadFleetPolicy = False
End Function

Private Function LoadFleetPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadFleetPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetPolicy2", Err.Number, Err.Description
    LoadFleetPolicy2 = False
End Function

Private Function LoadFleetPolicy3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetPolicy3 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadFleetPolicy3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetPolicy3", Err.Number, Err.Description
    LoadFleetPolicy3 = False
End Function

Private Function LoadFleetPolicy4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM FLEET_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadFleetPolicy4 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadFleetPolicy4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadFleetPolicy4", Err.Number, Err.Description
    LoadFleetPolicy4 = False
End Function

Public Function CheckFleetPolicy83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckFleetPolicy83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckFleetPolicy83 = "REFER"
        Case cAmount > cLimit
            CheckFleetPolicy83 = "REVIEW"
        Case Else
            CheckFleetPolicy83 = "OK"
    End Select
End Function

Public Function CheckFleetPolicy60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckFleetPolicy60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckFleetPolicy60 = "REFER"
        Case cAmount > cLimit
            CheckFleetPolicy60 = "REVIEW"
        Case Else
            CheckFleetPolicy60 = "OK"
    End Select
End Function

