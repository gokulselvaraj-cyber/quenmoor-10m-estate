VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerStorageLineslip"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_LineslipNo As String
Private m_StorageRef As String
Private m_TreatyRef As String
Private m_LineCount As Long
Private m_GrossWeightKg As Currency
Private m_PortOfDischarge As String
Private m_SurveyorRef As String
Private m_TaxAmount As Currency
Private m_ContactEmail As String
Private m_ExpiryDate As Date
Private m_VoyageRef As String

Public Property Get LineslipNo() As String
    LineslipNo = m_LineslipNo
End Property

Public Property Let LineslipNo(ByVal vNewValue As String)
    m_LineslipNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Private Function LoadAmerStorageLineslip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_LINESLIP WHERE LINESLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageLineslip = False
    Else
        m_LineslipNo = rs.Fields("LINESLIP_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadAmerStorageLineslip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageLineslip", Err.Number, Err.Description
    LoadAmerStorageLineslip = False
End Function

Public Function CheckAmerStorageLineslip67(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageLineslip67 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageLineslip67 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageLineslip67 = "REVIEW"
        Case Else
            CheckAmerStorageLineslip67 = "OK"
    End Select
End Function

Public Function CheckAmerStorageLineslip2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageLineslip2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageLineslip2 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageLineslip2 = "REVIEW"
        Case Else
            CheckAmerStorageLineslip2 = "OK"
    End Select
End Function

Public Function CheckAmerStorageLineslip51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageLineslip51 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerStorageLineslip51 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageLineslip51 = "REVIEW"
        Case Else
            CheckAmerStorageLineslip51 = "OK"
    End Select
End Function

