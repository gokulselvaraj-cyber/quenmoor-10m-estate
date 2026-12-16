VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaLiabilityStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_LiabilityRef As String
Private m_ContactEmail As String
Private m_ContainerCount As Long
Private m_PortOfLoading As String
Private m_CancelledFlag As Boolean
Private m_PortOfDischarge As String
Private m_EffectiveDate As Date
Private m_RatePct As Currency
Private m_CreatedTs As Date
Private m_PerilCode As String
Private m_TreatyRef As String
Private m_Remarks As String

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get LiabilityRef() As String
    LiabilityRef = m_LiabilityRef
End Property

Public Property Let LiabilityRef(ByVal vNewValue As String)
    m_LiabilityRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Function CheckIberiaLiabilityStatement38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityStatement38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaLiabilityStatement38 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityStatement38 = "REVIEW"
        Case Else
            CheckIberiaLiabilityStatement38 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaLiabilityStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityStatement", Err.Number, Err.Description
    LoadIberiaLiabilityStatement = False
End Function

Public Function CheckIberiaLiabilityStatement89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityStatement89 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityStatement89 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityStatement89 = "REVIEW"
        Case Else
            CheckIberiaLiabilityStatement89 = "OK"
    End Select
End Function

Public Function CheckIberiaLiabilityStatement98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityStatement98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaLiabilityStatement98 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityStatement98 = "REVIEW"
        Case Else
            CheckIberiaLiabilityStatement98 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityStatement2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityStatement2 = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadIberiaLiabilityStatement2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityStatement2", Err.Number, Err.Description
    LoadIberiaLiabilityStatement2 = False
End Function

