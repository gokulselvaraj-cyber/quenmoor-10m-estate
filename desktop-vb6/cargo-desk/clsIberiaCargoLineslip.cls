VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaCargoLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_CargoRef As String
Private m_CreatedBy As String
Private m_PortOfLoading As String
Private m_SumInsured As Currency
Private m_ApprovedFlag As Boolean
Private m_GrossWeightKg As Currency
Private m_Priority As Long
Private m_PerilCode As String

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Function CheckIberiaCargoLineslip52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoLineslip52 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaCargoLineslip52 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoLineslip52 = "REVIEW"
        Case Else
            CheckIberiaCargoLineslip52 = "OK"
    End Select
End Function

Public Function CheckIberiaCargoLineslip57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoLineslip57 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoLineslip57 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoLineslip57 = "REVIEW"
        Case Else
            CheckIberiaCargoLineslip57 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadIberiaCargoLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoLineslip", Err.Number, Err.Description
    LoadIberiaCargoLineslip = False
End Function

Public Function CheckIberiaCargoLineslip39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoLineslip39 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaCargoLineslip39 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoLineslip39 = "REVIEW"
        Case Else
            CheckIberiaCargoLineslip39 = "OK"
    End Select
End Function

Public Function CheckIberiaCargoLineslip58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoLineslip58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaCargoLineslip58 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoLineslip58 = "REVIEW"
        Case Else
            CheckIberiaCargoLineslip58 = "OK"
    End Select
End Function

Public Function CheckIberiaCargoLineslip8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoLineslip8 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaCargoLineslip8 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoLineslip8 = "REVIEW"
        Case Else
            CheckIberiaCargoLineslip8 = "OK"
    End Select
End Function

Public Function CheckIberiaCargoLineslip22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaCargoLineslip22 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaCargoLineslip22 = "REFER"
        Case cAmount > cLimit
            CheckIberiaCargoLineslip22 = "REVIEW"
        Case Else
            CheckIberiaCargoLineslip22 = "OK"
    End Select
End Function

Private Function LoadIberiaCargoLineslip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_CARGO_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaCargoLineslip2 = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadIberiaCargoLineslip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaCargoLineslip2", Err.Number, Err.Description
    LoadIberiaCargoLineslip2 = False
End Function

