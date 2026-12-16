VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicReinsurancePolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_ReinsuranceRef As String
Private m_CurrencyCode As String
Private m_PerilCode As String
Private m_Priority As Long
Private m_TreatyRef As String
Private m_Quantity As Long
Private m_VoyageRef As String
Private m_ExpiryDate As Date
Private m_UpdatedTs As Date
Private m_CreatedTs As Date

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get Priority() As Long
    Priority = m_Priority
End Property

Public Property Let Priority(ByVal vNewValue As Long)
    m_Priority = vNewValue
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

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get UpdatedTs() As Date
    UpdatedTs = m_UpdatedTs
End Property

Public Property Let UpdatedTs(ByVal vNewValue As Date)
    m_UpdatedTs = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Function CheckNordicReinsurancePolicy40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePolicy40 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsurancePolicy40 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePolicy40 = "REVIEW"
        Case Else
            CheckNordicReinsurancePolicy40 = "OK"
    End Select
End Function

Public Function CheckNordicReinsurancePolicy72(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePolicy72 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsurancePolicy72 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePolicy72 = "REVIEW"
        Case Else
            CheckNordicReinsurancePolicy72 = "OK"
    End Select
End Function

Public Function CheckNordicReinsurancePolicy14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePolicy14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsurancePolicy14 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePolicy14 = "REVIEW"
        Case Else
            CheckNordicReinsurancePolicy14 = "OK"
    End Select
End Function

Public Function CheckNordicReinsurancePolicy58(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePolicy58 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicReinsurancePolicy58 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePolicy58 = "REVIEW"
        Case Else
            CheckNordicReinsurancePolicy58 = "OK"
    End Select
End Function

Public Function CheckNordicReinsurancePolicy80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePolicy80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicReinsurancePolicy80 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePolicy80 = "REVIEW"
        Case Else
            CheckNordicReinsurancePolicy80 = "OK"
    End Select
End Function

Private Function LoadNordicReinsurancePolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsurancePolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        LoadNordicReinsurancePolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsurancePolicy", Err.Number, Err.Description
    LoadNordicReinsurancePolicy = False
End Function

Public Function CheckNordicReinsurancePolicy4(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePolicy4 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsurancePolicy4 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePolicy4 = "REVIEW"
        Case Else
            CheckNordicReinsurancePolicy4 = "OK"
    End Select
End Function

