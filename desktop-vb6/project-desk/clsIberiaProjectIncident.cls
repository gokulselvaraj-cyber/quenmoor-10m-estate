VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaProjectIncident"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_IncidentNo As String
Private m_ProjectRef As String
Private m_TaxAmount As Currency
Private m_LienFlag As Boolean
Private m_Priority As Long
Private m_ExpiryDate As Date
Private m_SumInsured As Currency
Private m_GrossWeightKg As Currency
Private m_CargoClass As String
Private m_Remarks As String
Private m_ContactEmail As String

Public Property Get IncidentNo() As String
    IncidentNo = m_IncidentNo
End Property

Public Property Let IncidentNo(ByVal vNewValue As String)
    m_IncidentNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Function CheckIberiaProjectIncident89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectIncident89 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaProjectIncident89 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectIncident89 = "REVIEW"
        Case Else
            CheckIberiaProjectIncident89 = "OK"
    End Select
End Function

Private Function LoadIberiaProjectIncident(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_INCIDENT WHERE INCIDENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectIncident = False
    Else
        m_IncidentNo = rs.Fields("INCIDENT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadIberiaProjectIncident = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectIncident", Err.Number, Err.Description
    LoadIberiaProjectIncident = False
End Function

Public Function CheckIberiaProjectIncident29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectIncident29 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaProjectIncident29 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectIncident29 = "REVIEW"
        Case Else
            CheckIberiaProjectIncident29 = "OK"
    End Select
End Function

Public Function CheckIberiaProjectIncident71(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectIncident71 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectIncident71 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectIncident71 = "REVIEW"
        Case Else
            CheckIberiaProjectIncident71 = "OK"
    End Select
End Function

Public Function CheckIberiaProjectIncident84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectIncident84 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectIncident84 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectIncident84 = "REVIEW"
        Case Else
            CheckIberiaProjectIncident84 = "OK"
    End Select
End Function

