VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerCargoPremium"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PremiumNo As String
Private m_CargoRef As String
Private m_LineCount As Long
Private m_PerilCode As String
Private m_CreatedTs As Date
Private m_SurveyorRef As String
Private m_BrokerRef As String
Private m_Priority As Long
Private m_InsuredName As String

Public Property Get PremiumNo() As String
    PremiumNo = m_PremiumNo
End Property

Public Property Let PremiumNo(ByVal vNewValue As String)
    m_PremiumNo = vNewValue
End Property

Public Property Get CargoRef() As String
    CargoRef = m_CargoRef
End Property

Public Property Let CargoRef(ByVal vNewValue As String)
    m_CargoRef = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Private Function LoadAmerCargoPremium(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoPremium = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerCargoPremium = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoPremium", Err.Number, Err.Description
    LoadAmerCargoPremium = False
End Function

Private Function LoadAmerCargoPremium2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoPremium2 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerCargoPremium2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoPremium2", Err.Number, Err.Description
    LoadAmerCargoPremium2 = False
End Function

Private Function LoadAmerCargoPremium3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoPremium3 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerCargoPremium3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoPremium3", Err.Number, Err.Description
    LoadAmerCargoPremium3 = False
End Function

Private Function LoadAmerCargoPremium4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_PREMIUM WHERE PREMIUM_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoPremium4 = False
    Else
        m_PremiumNo = rs.Fields("PREMIUM_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadAmerCargoPremium4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoPremium4", Err.Number, Err.Description
    LoadAmerCargoPremium4 = False
End Function

