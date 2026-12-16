VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsApacStorageContainer"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_ContainerNo As String
Private m_StorageRef As String
Private m_Remarks As String
Private m_ContactEmail As String
Private m_UpdatedTs As Date
Private m_GrossAmount As Currency
Private m_DeductibleAmount As Currency
Private m_InsuredName As String
Private m_VoyageRef As String

Public Property Get ContainerNo() As String
    ContainerNo = m_ContainerNo
End Property

Public Property Let ContainerNo(ByVal vNewValue As String)
    m_ContainerNo = vNewValue
End Property

Public Property Get StorageRef() As String
    StorageRef = m_StorageRef
End Property

Public Property Let StorageRef(ByVal vNewValue As String)
    m_StorageRef = vNewValue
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

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Public Property Get InsuredName() As String
    InsuredName = m_InsuredName
End Property

Public Property Let InsuredName(ByVal vNewValue As String)
    m_InsuredName = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Private Function LoadApacStorageContainer(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageContainer = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadApacStorageContainer = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageContainer", Err.Number, Err.Description
    LoadApacStorageContainer = False
End Function

Public Function CheckApacStorageContainer87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageContainer87 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacStorageContainer87 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageContainer87 = "REVIEW"
        Case Else
            CheckApacStorageContainer87 = "OK"
    End Select
End Function

Public Function CheckApacStorageContainer55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageContainer55 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacStorageContainer55 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageContainer55 = "REVIEW"
        Case Else
            CheckApacStorageContainer55 = "OK"
    End Select
End Function

Public Function CheckApacStorageContainer63(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacStorageContainer63 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacStorageContainer63 = "REFER"
        Case cAmount > cLimit
            CheckApacStorageContainer63 = "REVIEW"
        Case Else
            CheckApacStorageContainer63 = "OK"
    End Select
End Function

Private Function LoadApacStorageContainer2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageContainer2 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadApacStorageContainer2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageContainer2", Err.Number, Err.Description
    LoadApacStorageContainer2 = False
End Function

Private Function LoadApacStorageContainer3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_STORAGE_CONTAINER WHERE CONTAINER_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacStorageContainer3 = False
    Else
        m_ContainerNo = rs.Fields("CONTAINER_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadApacStorageContainer3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacStorageContainer3", Err.Number, Err.Description
    LoadApacStorageContainer3 = False
End Function

