VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsLiabilityDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_LiabilityRef As String
Private m_ReserveAmount As Currency
Private m_PortOfLoading As String
Private m_TreatyRef As String
Private m_CountryCode As String
Private m_ContactEmail As String
Private m_Remarks As String
Private m_ApprovedFlag As Boolean
Private m_SettlementDate As Date

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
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

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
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

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Private Function LoadLiabilityDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadLiabilityDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityDocument", Err.Number, Err.Description
    LoadLiabilityDocument = False
End Function

Private Function LoadLiabilityDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadLiabilityDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityDocument2", Err.Number, Err.Description
    LoadLiabilityDocument2 = False
End Function

Public Function CheckLiabilityDocument78(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityDocument78 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityDocument78 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityDocument78 = "REVIEW"
        Case Else
            CheckLiabilityDocument78 = "OK"
    End Select
End Function

