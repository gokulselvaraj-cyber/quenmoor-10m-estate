VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaHullPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_HullRef As String
Private m_Remarks As String
Private m_BrokerRef As String
Private m_ReserveAmount As Currency
Private m_ApprovedFlag As Boolean
Private m_LienFlag As Boolean
Private m_SurveyorRef As String
Private m_RatePct As Currency

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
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

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Function CheckIberiaHullPremium58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullPremium58 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullPremium58 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullPremium58 = "REVIEW"
        Case Else
            CheckIberiaHullPremium58 = "OK"
    End Select
End Function

Public Function CheckIberiaHullPremium23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullPremium23 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullPremium23 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullPremium23 = "REVIEW"
        Case Else
            CheckIberiaHullPremium23 = "OK"
    End Select
End Function

Private Function LoadIberiaHullPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaHullPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullPremium", Err.Number, Err.Description
    LoadIberiaHullPremium = False
End Function

Private Function LoadIberiaHullPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaHullPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullPremium2", Err.Number, Err.Description
    LoadIberiaHullPremium2 = False
End Function

Public Function CheckIberiaHullPremium31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullPremium31 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaHullPremium31 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullPremium31 = "REVIEW"
        Case Else
            CheckIberiaHullPremium31 = "OK"
    End Select
End Function

Private Function LoadIberiaHullPremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullPremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaHullPremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullPremium3", Err.Number, Err.Description
    LoadIberiaHullPremium3 = False
End Function

