VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaProjectDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_ProjectRef As String
Private m_CurrencyCode As String
Private m_CreatedBy As String
Private m_UpdatedTs As Date
Private m_CountryCode As String
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_CargoClass As String
Private m_StatusCode As String
Private m_Quantity As Long
Private m_SurveyorRef As String

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get TreatyRef() As String
    TreatyRef = m_TreatyRef
End Property

Public Property Let TreatyRef(ByVal vNewValue As String)
    m_TreatyRef = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Private Function LoadIberiaProjectDeductible(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectDeductible = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadIberiaProjectDeductible = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectDeductible", Err.Number, Err.Description
    LoadIberiaProjectDeductible = False
End Function

Private Function LoadIberiaProjectDeductible2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectDeductible2 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadIberiaProjectDeductible2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectDeductible2", Err.Number, Err.Description
    LoadIberiaProjectDeductible2 = False
End Function

Private Function LoadIberiaProjectDeductible3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectDeductible3 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadIberiaProjectDeductible3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectDeductible3", Err.Number, Err.Description
    LoadIberiaProjectDeductible3 = False
End Function

Public Function CheckIberiaProjectDeductible34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectDeductible34 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaProjectDeductible34 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectDeductible34 = "REVIEW"
        Case Else
            CheckIberiaProjectDeductible34 = "OK"
    End Select
End Function

Private Function LoadIberiaProjectDeductible4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectDeductible4 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadIberiaProjectDeductible4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectDeductible4", Err.Number, Err.Description
    LoadIberiaProjectDeductible4 = False
End Function

Public Function CheckIberiaProjectDeductible93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectDeductible93 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaProjectDeductible93 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectDeductible93 = "REVIEW"
        Case Else
            CheckIberiaProjectDeductible93 = "OK"
    End Select
End Function

