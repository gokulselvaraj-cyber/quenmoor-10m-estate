VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerOffshoreDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_OffshoreRef As String
Private m_GrossWeightKg As Currency
Private m_VesselName As String
Private m_LienFlag As Boolean
Private m_PortOfLoading As String
Private m_ReserveAmount As Currency
Private m_SettlementDate As Date
Private m_NetAmount As Currency

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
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

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Private Function LoadAmerOffshoreDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadAmerOffshoreDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreDocument", Err.Number, Err.Description
    LoadAmerOffshoreDocument = False
End Function

Public Function CheckAmerOffshoreDocument67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreDocument67 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreDocument67 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreDocument67 = "REVIEW"
        Case Else
            CheckAmerOffshoreDocument67 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreDocument65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreDocument65 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreDocument65 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreDocument65 = "REVIEW"
        Case Else
            CheckAmerOffshoreDocument65 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreDocument92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreDocument92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreDocument92 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreDocument92 = "REVIEW"
        Case Else
            CheckAmerOffshoreDocument92 = "OK"
    End Select
End Function

Private Function LoadAmerOffshoreDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        LoadAmerOffshoreDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreDocument2", Err.Number, Err.Description
    LoadAmerOffshoreDocument2 = False
End Function

Public Function CheckAmerOffshoreDocument20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreDocument20 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerOffshoreDocument20 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreDocument20 = "REVIEW"
        Case Else
            CheckAmerOffshoreDocument20 = "OK"
    End Select
End Function

Public Function CheckAmerOffshoreDocument40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreDocument40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerOffshoreDocument40 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreDocument40 = "REVIEW"
        Case Else
            CheckAmerOffshoreDocument40 = "OK"
    End Select
End Function

