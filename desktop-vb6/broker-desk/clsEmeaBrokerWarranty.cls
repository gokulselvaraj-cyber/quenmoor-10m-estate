VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsEmeaBrokerWarranty"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_WarrantyNo As String
Private m_BrokerRef As String
Private m_Quantity As Long
Private m_LineCount As Long
Private m_Remarks As String
Private m_TaxAmount As Currency
Private m_CargoClass As String
Private m_ExpiryDate As Date
Private m_DeductibleAmount As Currency
Private m_SurveyorRef As String
Private m_VoyageRef As String
Private m_SumInsured As Currency
Private m_CreatedBy As String
Private m_CancelledFlag As Boolean

Public Property Get WarrantyNo() As String
    WarrantyNo = m_WarrantyNo
End Property

Public Property Let WarrantyNo(ByVal vNewValue As String)
    m_WarrantyNo = vNewValue
End Property

Public Property Get BrokerRef() As String
    BrokerRef = m_BrokerRef
End Property

Public Property Let BrokerRef(ByVal vNewValue As String)
    m_BrokerRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get TaxAmount() As Currency
    TaxAmount = m_TaxAmount
End Property

Public Property Let TaxAmount(ByVal vNewValue As Currency)
    m_TaxAmount = vNewValue
End Property

Public Property Get CargoClass() As String
    CargoClass = m_CargoClass
End Property

Public Property Let CargoClass(ByVal vNewValue As String)
    m_CargoClass = vNewValue
End Property

Public Property Get ExpiryDate() As Date
    ExpiryDate = m_ExpiryDate
End Property

Public Property Let ExpiryDate(ByVal vNewValue As Date)
    m_ExpiryDate = vNewValue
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

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get CreatedBy() As String
    CreatedBy = m_CreatedBy
End Property

Public Property Let CreatedBy(ByVal vNewValue As String)
    m_CreatedBy = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Private Function LoadEmeaBrokerWarranty(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerWarranty = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaBrokerWarranty = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerWarranty", Err.Number, Err.Description
    LoadEmeaBrokerWarranty = False
End Function

Private Function LoadEmeaBrokerWarranty2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerWarranty2 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaBrokerWarranty2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerWarranty2", Err.Number, Err.Description
    LoadEmeaBrokerWarranty2 = False
End Function

Public Function CheckEmeaBrokerWarranty73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerWarranty73 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaBrokerWarranty73 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerWarranty73 = "REVIEW"
        Case Else
            CheckEmeaBrokerWarranty73 = "OK"
    End Select
End Function

Private Function LoadEmeaBrokerWarranty3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerWarranty3 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaBrokerWarranty3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerWarranty3", Err.Number, Err.Description
    LoadEmeaBrokerWarranty3 = False
End Function

Public Function CheckEmeaBrokerWarranty29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaBrokerWarranty29 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaBrokerWarranty29 = "REFER"
        Case cAmount > cLimit
            CheckEmeaBrokerWarranty29 = "REVIEW"
        Case Else
            CheckEmeaBrokerWarranty29 = "OK"
    End Select
End Function

Private Function LoadEmeaBrokerWarranty4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_BROKER_WARRANTY WHERE WARRANTY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaBrokerWarranty4 = False
    Else
        m_WarrantyNo = rs.Fields("WARRANTY_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadEmeaBrokerWarranty4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaBrokerWarranty4", Err.Number, Err.Description
    LoadEmeaBrokerWarranty4 = False
End Function

