VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicProjectWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_ProjectRef As String
Private m_CreatedTs As Date
Private m_ContainerCount As Long
Private m_UpdatedTs As Date
Private m_StatusCode As String
Private m_Priority As Long
Private m_Quantity As Long
Private m_TaxAmount As Currency
Private m_DeductibleAmount As Currency
Private m_ContactEmail As String
Private m_CreatedBy As String
Private m_InsuredName As String
Private m_CountryCode As String

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get ContainerCount() As Long
    ContainerCount = m_ContainerCount
End Property

Public Property Let ContainerCount(ByVal vNewValue As Long)
    m_ContainerCount = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get ContactEmail() As String
    ContactEmail = m_ContactEmail
End Property

Public Property Let ContactEmail(ByVal vNewValue As String)
    m_ContactEmail = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Function CheckNordicProjectWarranty80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectWarranty80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicProjectWarranty80 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectWarranty80 = "REVIEW"
        Case Else
            CheckNordicProjectWarranty80 = "OK"
    End Select
End Function

Public Function CheckNordicProjectWarranty29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectWarranty29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectWarranty29 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectWarranty29 = "REVIEW"
        Case Else
            CheckNordicProjectWarranty29 = "OK"
    End Select
End Function

Public Function CheckNordicProjectWarranty10(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectWarranty10 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicProjectWarranty10 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectWarranty10 = "REVIEW"
        Case Else
            CheckNordicProjectWarranty10 = "OK"
    End Select
End Function

Private Function LoadNordicProjectWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_PROJECT_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicProjectWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadNordicProjectWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicProjectWarranty", Err.Number, Err.Description
    LoadNordicProjectWarranty = False
End Function

Public Function CheckNordicProjectWarranty26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicProjectWarranty26 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicProjectWarranty26 = "REFER"
        Case cAmount > cLimit
            CheckNordicProjectWarranty26 = "REVIEW"
        Case Else
            CheckNordicProjectWarranty26 = "OK"
    End Select
End Function

