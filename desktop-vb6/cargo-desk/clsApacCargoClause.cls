VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacCargoClause"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ClauseNo As String
Private m_CargoRef As String
Private m_Remarks As String
Private m_LineCount As Long
Private m_TaxAmount As Currency
Private m_Priority As Long
Private m_BrokerRef As String
Private m_CountryCode As String
Private m_SurveyorRef As String
Private m_TreatyRef As String

Public Property Get ClauseNo() As String
    ClauseNo = m_ClauseNo
End Property

Public Property Let ClauseNo(ByVal vNewValue As String)
    m_ClauseNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Private Function LoadApacCargoClause(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoClause = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacCargoClause = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoClause", Err.Number, Err.Description
    LoadApacCargoClause = False
End Function

Public Function CheckApacCargoClause95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoClause95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoClause95 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoClause95 = "REVIEW"
        Case Else
            CheckApacCargoClause95 = "OK"
    End Select
End Function

Private Function LoadApacCargoClause2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_CLAUSE WHERE CLAUSE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoClause2 = False
    Else
        m_ClauseNo = rs.Fields("CLAUSE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadApacCargoClause2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoClause2", Err.Number, Err.Description
    LoadApacCargoClause2 = False
End Function

