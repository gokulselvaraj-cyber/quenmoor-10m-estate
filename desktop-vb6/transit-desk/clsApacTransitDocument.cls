VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacTransitDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_TransitRef As String
Private m_ExpiryDate As Date
Private m_LienFlag As Boolean
Private m_SumInsured As Currency
Private m_CreatedBy As String
Private m_UpdatedTs As Date
Private m_ContactEmail As String
Private m_Remarks As String

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get TransitRef() As String
    TransitRef = m_TransitRef
End Property

Public Property Let TransitRef(ByVal vNewValue As String)
    m_TransitRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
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

Public Function CheckApacTransitDocument30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument30 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacTransitDocument30 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument30 = "REVIEW"
        Case Else
            CheckApacTransitDocument30 = "OK"
    End Select
End Function

Public Function CheckApacTransitDocument27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument27 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacTransitDocument27 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument27 = "REVIEW"
        Case Else
            CheckApacTransitDocument27 = "OK"
    End Select
End Function

Public Function CheckApacTransitDocument54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument54 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacTransitDocument54 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument54 = "REVIEW"
        Case Else
            CheckApacTransitDocument54 = "OK"
    End Select
End Function

Public Function CheckApacTransitDocument67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument67 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacTransitDocument67 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument67 = "REVIEW"
        Case Else
            CheckApacTransitDocument67 = "OK"
    End Select
End Function

Public Function CheckApacTransitDocument41(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument41 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacTransitDocument41 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument41 = "REVIEW"
        Case Else
            CheckApacTransitDocument41 = "OK"
    End Select
End Function

Public Function CheckApacTransitDocument64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument64 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacTransitDocument64 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument64 = "REVIEW"
        Case Else
            CheckApacTransitDocument64 = "OK"
    End Select
End Function

Public Function CheckApacTransitDocument47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitDocument47 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacTransitDocument47 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitDocument47 = "REVIEW"
        Case Else
            CheckApacTransitDocument47 = "OK"
    End Select
End Function

Private Function LoadApacTransitDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_TRANSIT_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacTransitDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadApacTransitDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacTransitDocument", Err.Number, Err.Description
    LoadApacTransitDocument = False
End Function

