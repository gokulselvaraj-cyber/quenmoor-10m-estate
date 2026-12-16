VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicProjectDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_ProjectRef As String
Private m_GrossWeightKg As Currency
Private m_RatePct As Currency
Private m_ReserveAmount As Currency
Private m_CreatedTs As Date
Private m_SettlementDate As Date
Private m_ApprovedFlag As Boolean
Private m_SumInsured As Currency
Private m_Quantity As Long
Private m_PortOfDischarge As String
Private m_Remarks As String

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Function CheckNordicProjectDocument83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectDocument83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectDocument83 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectDocument83 = "REVIEW"
        Case Else
            CheckNordicProjectDocument83 = "OK"
    End Select
End Function

Public Function CheckNordicProjectDocument7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectDocument7 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicProjectDocument7 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectDocument7 = "REVIEW"
        Case Else
            CheckNordicProjectDocument7 = "OK"
    End Select
End Function

Private Function LoadNordicProjectDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicProjectDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectDocument", Err.Number, Err.Description
    LoadNordicProjectDocument = False
End Function

Public Function CheckNordicProjectDocument97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectDocument97 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectDocument97 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectDocument97 = "REVIEW"
        Case Else
            CheckNordicProjectDocument97 = "OK"
    End Select
End Function

Public Function CheckNordicProjectDocument35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectDocument35 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicProjectDocument35 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectDocument35 = "REVIEW"
        Case Else
            CheckNordicProjectDocument35 = "OK"
    End Select
End Function

Private Function LoadNordicProjectDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicProjectDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectDocument2", Err.Number, Err.Description
    LoadNordicProjectDocument2 = False
End Function

Private Function LoadNordicProjectDocument3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectDocument3 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicProjectDocument3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectDocument3", Err.Number, Err.Description
    LoadNordicProjectDocument3 = False
End Function

