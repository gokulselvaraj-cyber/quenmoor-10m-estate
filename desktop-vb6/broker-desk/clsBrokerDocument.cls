VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsBrokerDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_BrokerRef As String
Private m_PortOfDischarge As String
Private m_TreatyRef As String
Private m_PerilCode As String
Private m_CreatedBy As String
Private m_PortOfLoading As String
Private m_Quantity As Long
Private m_Priority As Long
Private m_GrossAmount As Currency
Private m_ExpiryDate As Date

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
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

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Private Function LoadBrokerDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadBrokerDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerDocument", Err.Number, Err.Description
    LoadBrokerDocument = False
End Function

Private Function LoadBrokerDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM BROKER_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadBrokerDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadBrokerDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadBrokerDocument2", Err.Number, Err.Description
    LoadBrokerDocument2 = False
End Function

