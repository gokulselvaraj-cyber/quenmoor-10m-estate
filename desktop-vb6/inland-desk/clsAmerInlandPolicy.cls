VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsAmerInlandPolicy"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PolicyNo As String
Private m_InlandRef As String
Private m_CreatedBy As String
Private m_VoyageRef As String
Private m_CurrencyCode As String
Private m_LineCount As Long
Private m_ExpiryDate As Date
Private m_CargoClass As String
Private m_GrossWeightKg As Currency
Private m_ApprovedFlag As Boolean
Private m_PortOfDischarge As String

Public Property Get PolicyNo() As String
    PolicyNo = m_PolicyNo
End Property

Public Property Let PolicyNo(ByVal vNewValue As String)
    m_PolicyNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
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

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Private Function LoadAmerInlandPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadAmerInlandPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPolicy", Err.Number, Err.Description
    LoadAmerInlandPolicy = False
End Function

Public Function CheckAmerInlandPolicy65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandPolicy65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerInlandPolicy65 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandPolicy65 = "REVIEW"
        Case Else
            CheckAmerInlandPolicy65 = "OK"
    End Select
End Function

Private Function LoadAmerInlandPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadAmerInlandPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPolicy2", Err.Number, Err.Description
    LoadAmerInlandPolicy2 = False
End Function

Public Function CheckAmerInlandPolicy17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerInlandPolicy17 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerInlandPolicy17 = "REFER"
        Case cAmount > cLimit
            CheckAmerInlandPolicy17 = "REVIEW"
        Case Else
            CheckAmerInlandPolicy17 = "OK"
    End Select
End Function

Private Function LoadAmerInlandPolicy3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPolicy3 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadAmerInlandPolicy3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPolicy3", Err.Number, Err.Description
    LoadAmerInlandPolicy3 = False
End Function

Private Function LoadAmerInlandPolicy4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPolicy4 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadAmerInlandPolicy4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPolicy4", Err.Number, Err.Description
    LoadAmerInlandPolicy4 = False
End Function

Private Function LoadAmerInlandPolicy5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_INLAND_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerInlandPolicy5 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadAmerInlandPolicy5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerInlandPolicy5", Err.Number, Err.Description
    LoadAmerInlandPolicy5 = False
End Function

