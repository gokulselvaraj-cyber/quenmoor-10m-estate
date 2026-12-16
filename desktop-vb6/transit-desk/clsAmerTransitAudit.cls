VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerTransitAudit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_AuditNo As String
Private m_TransitRef As String
Private m_TaxAmount As Currency
Private m_Remarks As String
Private m_RatePct As Currency
Private m_PerilCode As String
Private m_Priority As Long
Private m_NetAmount As Currency
Private m_ContactEmail As String

Public Property Get AuditNo() As String
    AuditNo = m_AuditNo
End Property

Public Property Let AuditNo(ByVal vNewValue As String)
    m_AuditNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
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

Public Function CheckAmerTransitAudit10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitAudit10 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerTransitAudit10 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitAudit10 = "REVIEW"
        Case Else
            CheckAmerTransitAudit10 = "OK"
    End Select
End Function

Private Function LoadAmerTransitAudit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitAudit = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadAmerTransitAudit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitAudit", Err.Number, Err.Description
    LoadAmerTransitAudit = False
End Function

Public Function CheckAmerTransitAudit11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerTransitAudit11 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerTransitAudit11 = "REFER"
        Case cAmount > cLimit
            CheckAmerTransitAudit11 = "REVIEW"
        Case Else
            CheckAmerTransitAudit11 = "OK"
    End Select
End Function

Private Function LoadAmerTransitAudit2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_TRANSIT_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerTransitAudit2 = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadAmerTransitAudit2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerTransitAudit2", Err.Number, Err.Description
    LoadAmerTransitAudit2 = False
End Function

