VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerOffshoreStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_OffshoreRef As String
Private m_VoyageRef As String
Private m_NetAmount As Currency
Private m_PortOfDischarge As String
Private m_LineCount As Long
Private m_ExpiryDate As Date
Private m_ContactEmail As String
Private m_CountryCode As String

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Private Function LoadAmerOffshoreStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadAmerOffshoreStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreStatement", Err.Number, Err.Description
    LoadAmerOffshoreStatement = False
End Function

Public Function CheckAmerOffshoreStatement28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerOffshoreStatement28 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerOffshoreStatement28 = "REFER"
        Case cAmount > cLimit
            CheckAmerOffshoreStatement28 = "REVIEW"
        Case Else
            CheckAmerOffshoreStatement28 = "OK"
    End Select
End Function

