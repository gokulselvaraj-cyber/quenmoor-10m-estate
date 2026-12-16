VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaProjectStatement"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_StatementNo As String
Private m_ProjectRef As String
Private m_PortOfDischarge As String
Private m_VesselName As String
Private m_TreatyRef As String
Private m_Quantity As Long
Private m_VoyageRef As String
Private m_EffectiveDate As Date
Private m_RatePct As Currency
Private m_PerilCode As String

Public Property Get StatementNo() As String
    StatementNo = m_StatementNo
End Property

Public Property Let StatementNo(ByVal vNewValue As String)
    m_StatementNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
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

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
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

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Function CheckEmeaProjectStatement52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectStatement52 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaProjectStatement52 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectStatement52 = "REVIEW"
        Case Else
            CheckEmeaProjectStatement52 = "OK"
    End Select
End Function

Public Function CheckEmeaProjectStatement88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectStatement88 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaProjectStatement88 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectStatement88 = "REVIEW"
        Case Else
            CheckEmeaProjectStatement88 = "OK"
    End Select
End Function

Private Function LoadEmeaProjectStatement(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_STATEMENT WHERE STATEMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectStatement = False
    Else
        m_StatementNo = rs.Fields("STATEMENT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadEmeaProjectStatement = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectStatement", Err.Number, Err.Description
    LoadEmeaProjectStatement = False
End Function

Public Function CheckEmeaProjectStatement26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectStatement26 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaProjectStatement26 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectStatement26 = "REVIEW"
        Case Else
            CheckEmeaProjectStatement26 = "OK"
    End Select
End Function

Public Function CheckEmeaProjectStatement33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectStatement33 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaProjectStatement33 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectStatement33 = "REVIEW"
        Case Else
            CheckEmeaProjectStatement33 = "OK"
    End Select
End Function

