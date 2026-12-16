VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsIberiaInlandDocument"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DocumentNo As String
Private m_InlandRef As String
Private m_PortOfLoading As String
Private m_GrossWeightKg As Currency
Private m_CurrencyCode As String
Private m_GrossAmount As Currency
Private m_Remarks As String
Private m_VesselName As String
Private m_CancelledFlag As Boolean

Public Property Get DocumentNo() As String
    DocumentNo = m_DocumentNo
End Property

Public Property Let DocumentNo(ByVal vNewValue As String)
    m_DocumentNo = vNewValue
End Property

Public Property Get InlandRef() As String
    InlandRef = m_InlandRef
End Property

Public Property Let InlandRef(ByVal vNewValue As String)
    m_InlandRef = vNewValue
End Property

Public Property Get PortOfLoading() As String
    PortOfLoading = m_PortOfLoading
End Property

Public Property Let PortOfLoading(ByVal vNewValue As String)
    m_PortOfLoading = vNewValue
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

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get Remarks() As String
    Remarks = m_Remarks
End Property

Public Property Let Remarks(ByVal vNewValue As String)
    m_Remarks = vNewValue
End Property

Public Property Get VesselName() As String
    VesselName = m_VesselName
End Property

Public Property Let VesselName(ByVal vNewValue As String)
    m_VesselName = vNewValue
End Property

Public Property Get CancelledFlag() As Boolean
    CancelledFlag = m_CancelledFlag
End Property

Public Property Let CancelledFlag(ByVal vNewValue As Boolean)
    m_CancelledFlag = vNewValue
End Property

Public Function CheckIberiaInlandDocument31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandDocument31 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandDocument31 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandDocument31 = "REVIEW"
        Case Else
            CheckIberiaInlandDocument31 = "OK"
    End Select
End Function

Public Function CheckIberiaInlandDocument15(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandDocument15 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandDocument15 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandDocument15 = "REVIEW"
        Case Else
            CheckIberiaInlandDocument15 = "OK"
    End Select
End Function

Private Function LoadIberiaInlandDocument(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandDocument = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadIberiaInlandDocument = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandDocument", Err.Number, Err.Description
    LoadIberiaInlandDocument = False
End Function

Private Function LoadIberiaInlandDocument2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandDocument2 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadIberiaInlandDocument2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandDocument2", Err.Number, Err.Description
    LoadIberiaInlandDocument2 = False
End Function

Public Function CheckIberiaInlandDocument33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandDocument33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaInlandDocument33 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandDocument33 = "REVIEW"
        Case Else
            CheckIberiaInlandDocument33 = "OK"
    End Select
End Function

Private Function LoadIberiaInlandDocument3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandDocument3 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadIberiaInlandDocument3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandDocument3", Err.Number, Err.Description
    LoadIberiaInlandDocument3 = False
End Function

Private Function LoadIberiaInlandDocument4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_INLAND_DOCUMENT WHERE DOCUMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaInlandDocument4 = False
    Else
        m_DocumentNo = rs.Fields("DOCUMENT_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        LoadIberiaInlandDocument4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaInlandDocument4", Err.Number, Err.Description
    LoadIberiaInlandDocument4 = False
End Function

Public Function CheckIberiaInlandDocument74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaInlandDocument74 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaInlandDocument74 = "REFER"
        Case cAmount > cLimit
            CheckIberiaInlandDocument74 = "REVIEW"
        Case Else
            CheckIberiaInlandDocument74 = "OK"
    End Select
End Function

