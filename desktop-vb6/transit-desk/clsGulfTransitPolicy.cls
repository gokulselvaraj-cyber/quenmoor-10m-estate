VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsGulfTransitPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_TransitRef As String
Private m_Remarks As String
Private m_CargoClass As String
Private m_CreatedTs As Date
Private m_SumInsured As Currency
Private m_PortOfDischarge As String
Private m_TaxAmount As Currency
Private m_NetAmount As Currency
Private m_ContactEmail As String

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Function CheckGulfTransitPolicy44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckGulfTransitPolicy44 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfTransitPolicy44 = "REFER"
        Case cAmount > cLimit
            CheckGulfTransitPolicy44 = "REVIEW"
        Case Else
            CheckGulfTransitPolicy44 = "OK"
    End Select
End Function

Private Function LoadGulfTransitPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_TRANSIT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfTransitPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadGulfTransitPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfTransitPolicy", Err.Number, Err.Description
    LoadGulfTransitPolicy = False
End Function

Private Function LoadGulfTransitPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_TRANSIT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfTransitPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadGulfTransitPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfTransitPolicy2", Err.Number, Err.Description
    LoadGulfTransitPolicy2 = False
End Function

