VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicHullPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_HullRef As String
Private m_PerilCode As String
Private m_LineCount As Long
Private m_StatusCode As String
Private m_UpdatedTs As Date
Private m_VoyageRef As String
Private m_SumInsured As Currency
Private m_InsuredName As String
Private m_Quantity As Long
Private m_SettlementDate As Date
Private m_TaxAmount As Currency
Private m_DeductibleAmount As Currency

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Function CheckNordicHullPolicy15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullPolicy15 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicHullPolicy15 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullPolicy15 = "REVIEW"
        Case Else
            CheckNordicHullPolicy15 = "OK"
    End Select
End Function

Private Function LoadNordicHullPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicHullPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullPolicy", Err.Number, Err.Description
    LoadNordicHullPolicy = False
End Function

