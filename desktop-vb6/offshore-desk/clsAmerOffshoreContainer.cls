VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerOffshoreContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_OffshoreRef As String
Private m_ContactEmail As String
Private m_DeductibleAmount As Currency
Private m_SurveyorRef As String
Private m_CurrencyCode As String
Private m_SumInsured As Currency
Private m_VoyageRef As String
Private m_GrossWeightKg As Currency
Private m_ApprovedFlag As Boolean
Private m_PortOfLoading As String
Private m_EffectiveDate As Date

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get OffshoreRef() As String
    OffshoreRef = m_OffshoreRef
End Property

Public Property Let OffshoreRef(ByVal vNewValue As String)
    m_OffshoreRef = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get SurveyorRef() As String
    SurveyorRef = m_SurveyorRef
End Property

Public Property Let SurveyorRef(ByVal vNewValue As String)
    m_SurveyorRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Private Function LoadAmerOffshoreContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadAmerOffshoreContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreContainer", Err.Number, Err.Description
    LoadAmerOffshoreContainer = False
End Function

Private Function LoadAmerOffshoreContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadAmerOffshoreContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreContainer2", Err.Number, Err.Description
    LoadAmerOffshoreContainer2 = False
End Function

Private Function LoadAmerOffshoreContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_OFFSHORE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerOffshoreContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadAmerOffshoreContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerOffshoreContainer3", Err.Number, Err.Description
    LoadAmerOffshoreContainer3 = False
End Function

