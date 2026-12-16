VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicReinsurancePayment"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_PaymentNo As String
Private m_ReinsuranceRef As String
Private m_GrossWeightKg As Currency
Private m_NetAmount As Currency
Private m_LienFlag As Boolean
Private m_EffectiveDate As Date
Private m_PortOfDischarge As String
Private m_PerilCode As String
Private m_StatusCode As String
Private m_CountryCode As String
Private m_LineCount As Long
Private m_CreatedTs As Date
Private m_ApprovedFlag As Boolean

Public Property Get PaymentNo() As String
    PaymentNo = m_PaymentNo
End Property

Public Property Let PaymentNo(ByVal vNewValue As String)
    m_PaymentNo = vNewValue
End Property

Public Property Get ReinsuranceRef() As String
    ReinsuranceRef = m_ReinsuranceRef
End Property

Public Property Let ReinsuranceRef(ByVal vNewValue As String)
    m_ReinsuranceRef = vNewValue
End Property

Public Property Get GrossWeightKg() As Currency
    GrossWeightKg = m_GrossWeightKg
End Property

Public Property Let GrossWeightKg(ByVal vNewValue As Currency)
    m_GrossWeightKg = vNewValue
End Property

Public Property Get NetAmount() As Currency
    NetAmount = m_NetAmount
End Property

Public Property Let NetAmount(ByVal vNewValue As Currency)
    m_NetAmount = vNewValue
End Property

Public Property Get LienFlag() As Boolean
    LienFlag = m_LienFlag
End Property

Public Property Let LienFlag(ByVal vNewValue As Boolean)
    m_LienFlag = vNewValue
End Property

Public Property Get EffectiveDate() As Date
    EffectiveDate = m_EffectiveDate
End Property

Public Property Let EffectiveDate(ByVal vNewValue As Date)
    m_EffectiveDate = vNewValue
End Property

Public Property Get PortOfDischarge() As String
    PortOfDischarge = m_PortOfDischarge
End Property

Public Property Let PortOfDischarge(ByVal vNewValue As String)
    m_PortOfDischarge = vNewValue
End Property

Public Property Get PerilCode() As String
    PerilCode = m_PerilCode
End Property

Public Property Let PerilCode(ByVal vNewValue As String)
    m_PerilCode = vNewValue
End Property

Public Property Get StatusCode() As String
    StatusCode = m_StatusCode
End Property

Public Property Let StatusCode(ByVal vNewValue As String)
    m_StatusCode = vNewValue
End Property

Public Property Get CountryCode() As String
    CountryCode = m_CountryCode
End Property

Public Property Let CountryCode(ByVal vNewValue As String)
    m_CountryCode = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get ApprovedFlag() As Boolean
    ApprovedFlag = m_ApprovedFlag
End Property

Public Property Let ApprovedFlag(ByVal vNewValue As Boolean)
    m_ApprovedFlag = vNewValue
End Property

Public Function CheckNordicReinsurancePayment74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicReinsurancePayment74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicReinsurancePayment74 = "REFER"
        Case cAmount > cLimit
            CheckNordicReinsurancePayment74 = "REVIEW"
        Case Else
            CheckNordicReinsurancePayment74 = "OK"
    End Select
End Function

Private Function LoadNordicReinsurancePayment(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_REINSURANCE_PAYMENT WHERE PAYMENT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicReinsurancePayment = False
    Else
        m_PaymentNo = rs.Fields("PAYMENT_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadNordicReinsurancePayment = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicReinsurancePayment", Err.Number, Err.Description
    LoadNordicReinsurancePayment = False
End Function

