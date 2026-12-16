VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaProjectCurrency"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_CurrencyNo As String
Private m_ProjectRef As String
Private m_RatePct As Currency
Private m_CreatedBy As String
Private m_ApprovedFlag As Boolean
Private m_LineCount As Long
Private m_GrossAmount As Currency
Private m_Quantity As Long
Private m_ReserveAmount As Currency
Private m_DeductibleAmount As Currency

Public Property Get CurrencyNo() As String
    CurrencyNo = m_CurrencyNo
End Property

Public Property Let CurrencyNo(ByVal vNewValue As String)
    m_CurrencyNo = vNewValue
End Property

Public Property Get ProjectRef() As String
    ProjectRef = m_ProjectRef
End Property

Public Property Let ProjectRef(ByVal vNewValue As String)
    m_ProjectRef = vNewValue
End Property

Public Property Get RatePct() As Currency
    RatePct = m_RatePct
End Property

Public Property Let RatePct(ByVal vNewValue As Currency)
    m_RatePct = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get ReserveAmount() As Currency
    ReserveAmount = m_ReserveAmount
End Property

Public Property Let ReserveAmount(ByVal vNewValue As Currency)
    m_ReserveAmount = vNewValue
End Property

Public Property Get DeductibleAmount() As Currency
    DeductibleAmount = m_DeductibleAmount
End Property

Public Property Let DeductibleAmount(ByVal vNewValue As Currency)
    m_DeductibleAmount = vNewValue
End Property

Private Function LoadEmeaProjectCurrency(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectCurrency = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadEmeaProjectCurrency = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectCurrency", Err.Number, Err.Description
    LoadEmeaProjectCurrency = False
End Function

Public Function CheckEmeaProjectCurrency61(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectCurrency61 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaProjectCurrency61 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectCurrency61 = "REVIEW"
        Case Else
            CheckEmeaProjectCurrency61 = "OK"
    End Select
End Function

Public Function CheckEmeaProjectCurrency31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaProjectCurrency31 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaProjectCurrency31 = "REFER"
        Case cAmount > cLimit
            CheckEmeaProjectCurrency31 = "REVIEW"
        Case Else
            CheckEmeaProjectCurrency31 = "OK"
    End Select
End Function

Private Function LoadEmeaProjectCurrency2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectCurrency2 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadEmeaProjectCurrency2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectCurrency2", Err.Number, Err.Description
    LoadEmeaProjectCurrency2 = False
End Function

Private Function LoadEmeaProjectCurrency3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectCurrency3 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadEmeaProjectCurrency3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectCurrency3", Err.Number, Err.Description
    LoadEmeaProjectCurrency3 = False
End Function

Private Function LoadEmeaProjectCurrency4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_PROJECT_CURRENCY WHERE CURRENCY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaProjectCurrency4 = False
    Else
        m_CurrencyNo = rs.Fields("CURRENCY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        LoadEmeaProjectCurrency4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaProjectCurrency4", Err.Number, Err.Description
    LoadEmeaProjectCurrency4 = False
End Function

