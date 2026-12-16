VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacReinsuranceDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_ReinsuranceRef As String
Private m_ExpiryDate As Date
Private m_VesselName As String
Private m_TreatyRef As String
Private m_ReserveAmount As Currency
Private m_LienFlag As Boolean
Private m_GrossAmount As Currency
Private m_CreatedBy As String

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Function CheckApacReinsuranceDocument23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceDocument23 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacReinsuranceDocument23 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceDocument23 = "REVIEW"
        Case Else
            CheckApacReinsuranceDocument23 = "OK"
    End Select
End Function

Public Function CheckApacReinsuranceDocument4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceDocument4 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceDocument4 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceDocument4 = "REVIEW"
        Case Else
            CheckApacReinsuranceDocument4 = "OK"
    End Select
End Function

Private Function LoadApacReinsuranceDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacReinsuranceDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceDocument", Err.Number, Err.Description
    LoadApacReinsuranceDocument = False
End Function

Private Function LoadApacReinsuranceDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacReinsuranceDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceDocument2", Err.Number, Err.Description
    LoadApacReinsuranceDocument2 = False
End Function

Public Function CheckApacReinsuranceDocument80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceDocument80 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacReinsuranceDocument80 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceDocument80 = "REVIEW"
        Case Else
            CheckApacReinsuranceDocument80 = "OK"
    End Select
End Function

Private Function LoadApacReinsuranceDocument3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceDocument3 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacReinsuranceDocument3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceDocument3", Err.Number, Err.Description
    LoadApacReinsuranceDocument3 = False
End Function

Private Function LoadApacReinsuranceDocument4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceDocument4 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacReinsuranceDocument4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceDocument4", Err.Number, Err.Description
    LoadApacReinsuranceDocument4 = False
End Function

Private Function LoadApacReinsuranceDocument5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceDocument5 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        LoadApacReinsuranceDocument5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceDocument5", Err.Number, Err.Description
    LoadApacReinsuranceDocument5 = False
End Function

