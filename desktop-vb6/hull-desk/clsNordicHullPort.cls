VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicHullPort"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PortNo As String
Private m_HullRef As String
Private m_BrokerRef As String
Private m_ReserveAmount As Currency
Private m_DeductibleAmount As Currency
Private m_CreatedBy As String
Private m_SurveyorRef As String
Private m_CargoClass As String
Private m_NetAmount As Currency
Private m_LienFlag As Boolean

Public Property Get PortNo() As String
    PortNo = m_PortNo
End Property

Public Property Let PortNo(ByVal vNewValue As String)
    m_PortNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Function CheckNordicHullPort79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullPort79 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicHullPort79 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullPort79 = "REVIEW"
        Case Else
            CheckNordicHullPort79 = "OK"
    End Select
End Function

Private Function LoadNordicHullPort(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullPort = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicHullPort = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullPort", Err.Number, Err.Description
    LoadNordicHullPort = False
End Function

Private Function LoadNordicHullPort2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_PORT WHERE PORT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullPort2 = False
    Else
        m_PortNo = rs.Fields("PORT_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadNordicHullPort2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullPort2", Err.Number, Err.Description
    LoadNordicHullPort2 = False
End Function

