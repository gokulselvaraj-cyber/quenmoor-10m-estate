VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaMarineDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_MarineRef As String
Private m_PerilCode As String
Private m_InsuredName As String
Private m_DeductibleAmount As Currency
Private m_VesselName As String
Private m_UpdatedTs As Date
Private m_SurveyorRef As String
Private m_ExpiryDate As Date
Private m_LienFlag As Boolean
Private m_SettlementDate As Date
Private m_GrossWeightKg As Currency
Private m_CurrencyCode As String
Private m_CancelledFlag As Boolean

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get MarineRef() As String
    MarineRef = m_MarineRef
End Property

Public Property Let MarineRef(ByVal vNewValue As String)
    m_MarineRef = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Function CheckIberiaMarineDocument14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDocument14 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaMarineDocument14 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDocument14 = "REVIEW"
        Case Else
            CheckIberiaMarineDocument14 = "OK"
    End Select
End Function

Public Function CheckIberiaMarineDocument12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaMarineDocument12 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaMarineDocument12 = "REFER"
        Case cAmount > cLimit
            CheckIberiaMarineDocument12 = "REVIEW"
        Case Else
            CheckIberiaMarineDocument12 = "OK"
    End Select
End Function

Private Function LoadIberiaMarineDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaMarineDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDocument", Err.Number, Err.Description
    LoadIberiaMarineDocument = False
End Function

Private Function LoadIberiaMarineDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaMarineDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDocument2", Err.Number, Err.Description
    LoadIberiaMarineDocument2 = False
End Function

Private Function LoadIberiaMarineDocument3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDocument3 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaMarineDocument3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDocument3", Err.Number, Err.Description
    LoadIberiaMarineDocument3 = False
End Function

Private Function LoadIberiaMarineDocument4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineDocument4 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        LoadIberiaMarineDocument4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineDocument4", Err.Number, Err.Description
    LoadIberiaMarineDocument4 = False
End Function

