VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaOffshoreAudit"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_AuditNo As String
Private m_OffshoreRef As String
Private m_Remarks As String
Private m_InsuredName As String
Private m_CancelledFlag As Boolean
Private m_VesselName As String
Private m_DeductibleAmount As Currency
Private m_EffectiveDate As Date
Private m_PortOfLoading As String
Private m_TreatyRef As String

Public Property Get AuditNo() As String
    AuditNo = m_AuditNo
End Property

Public Property Let AuditNo(ByVal vNewValue As String)
    m_AuditNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Function CheckIberiaOffshoreAudit21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreAudit21 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaOffshoreAudit21 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreAudit21 = "REVIEW"
        Case Else
            CheckIberiaOffshoreAudit21 = "OK"
    End Select
End Function

Public Function CheckIberiaOffshoreAudit82(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreAudit82 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaOffshoreAudit82 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreAudit82 = "REVIEW"
        Case Else
            CheckIberiaOffshoreAudit82 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreAudit(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreAudit = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaOffshoreAudit = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreAudit", Err.Number, Err.Description
    LoadIberiaOffshoreAudit = False
End Function

Public Function CheckIberiaOffshoreAudit39(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreAudit39 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaOffshoreAudit39 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreAudit39 = "REVIEW"
        Case Else
            CheckIberiaOffshoreAudit39 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreAudit2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreAudit2 = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaOffshoreAudit2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreAudit2", Err.Number, Err.Description
    LoadIberiaOffshoreAudit2 = False
End Function

Public Function CheckIberiaOffshoreAudit30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreAudit30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaOffshoreAudit30 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreAudit30 = "REVIEW"
        Case Else
            CheckIberiaOffshoreAudit30 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreAudit3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_AUDIT WHERE AUDIT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreAudit3 = False
    Else
        m_AuditNo = rs.Fields("AUDIT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaOffshoreAudit3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreAudit3", Err.Number, Err.Description
    LoadIberiaOffshoreAudit3 = False
End Function

Public Function CheckIberiaOffshoreAudit91(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreAudit91 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaOffshoreAudit91 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreAudit91 = "REVIEW"
        Case Else
            CheckIberiaOffshoreAudit91 = "OK"
    End Select
End Function

