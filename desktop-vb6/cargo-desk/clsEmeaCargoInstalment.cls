VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaCargoInstalment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_InstalmentNo As String
Private m_CargoRef As String
Private m_LienFlag As Boolean
Private m_TreatyRef As String
Private m_NetAmount As Currency
Private m_GrossWeightKg As Currency
Private m_VoyageRef As String
Private m_ApprovedFlag As Boolean
Private m_LineCount As Long
Private m_ContainerCount As Long
Private m_Priority As Long
Private m_RatePct As Currency

Public Property Get InstalmentNo() As String
    InstalmentNo = m_InstalmentNo
End Property

Public Property Let InstalmentNo(ByVal vNewValue As String)
    m_InstalmentNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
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

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Private Function LoadEmeaCargoInstalment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoInstalment = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadEmeaCargoInstalment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoInstalment", Err.Number, Err.Description
    LoadEmeaCargoInstalment = False
End Function

Private Function LoadEmeaCargoInstalment2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_CARGO_INSTALMENT WHERE INSTALMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaCargoInstalment2 = False
    Else
        m_InstalmentNo = rs.Fields("INSTALMENT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadEmeaCargoInstalment2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaCargoInstalment2", Err.Number, Err.Description
    LoadEmeaCargoInstalment2 = False
End Function

