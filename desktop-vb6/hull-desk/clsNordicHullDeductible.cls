VERSION 1.0 CLASS
BEGIN
  MultiUse = -1  'True
  Persistable = 0  'NotPersistable
  DataBindingBehavior = 0  'vbNone
  DataSourceBehavior  = 0  'vbNone
  MTSTransactionMode  = 0  'NotAnMTSObject
END
Attribute VB_Name = "clsNordicHullDeductible"
Attribute VB_GlobalNameSpace = False
Attribute VB_Creatable = True
Attribute VB_PredeclaredId = False
Attribute VB_Exposed = True
Option Explicit

Private m_DeductibleNo As String
Private m_HullRef As String
Private m_SettlementDate As Date
Private m_GrossAmount As Currency
Private m_SumInsured As Currency
Private m_CreatedTs As Date
Private m_LineCount As Long
Private m_CurrencyCode As String
Private m_VoyageRef As String
Private m_Quantity As Long

Public Property Get DeductibleNo() As String
    DeductibleNo = m_DeductibleNo
End Property

Public Property Let DeductibleNo(ByVal vNewValue As String)
    m_DeductibleNo = vNewValue
End Property

Public Property Get HullRef() As String
    HullRef = m_HullRef
End Property

Public Property Let HullRef(ByVal vNewValue As String)
    m_HullRef = vNewValue
End Property

Public Property Get SettlementDate() As Date
    SettlementDate = m_SettlementDate
End Property

Public Property Let SettlementDate(ByVal vNewValue As Date)
    m_SettlementDate = vNewValue
End Property

Public Property Get GrossAmount() As Currency
    GrossAmount = m_GrossAmount
End Property

Public Property Let GrossAmount(ByVal vNewValue As Currency)
    m_GrossAmount = vNewValue
End Property

Public Property Get SumInsured() As Currency
    SumInsured = m_SumInsured
End Property

Public Property Let SumInsured(ByVal vNewValue As Currency)
    m_SumInsured = vNewValue
End Property

Public Property Get CreatedTs() As Date
    CreatedTs = m_CreatedTs
End Property

Public Property Let CreatedTs(ByVal vNewValue As Date)
    m_CreatedTs = vNewValue
End Property

Public Property Get LineCount() As Long
    LineCount = m_LineCount
End Property

Public Property Let LineCount(ByVal vNewValue As Long)
    m_LineCount = vNewValue
End Property

Public Property Get CurrencyCode() As String
    CurrencyCode = m_CurrencyCode
End Property

Public Property Let CurrencyCode(ByVal vNewValue As String)
    m_CurrencyCode = vNewValue
End Property

Public Property Get VoyageRef() As String
    VoyageRef = m_VoyageRef
End Property

Public Property Let VoyageRef(ByVal vNewValue As String)
    m_VoyageRef = vNewValue
End Property

Public Property Get Quantity() As Long
    Quantity = m_Quantity
End Property

Public Property Let Quantity(ByVal vNewValue As Long)
    m_Quantity = vNewValue
End Property

Public Function CheckNordicHullDeductible54(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullDeductible54 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullDeductible54 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullDeductible54 = "REVIEW"
        Case Else
            CheckNordicHullDeductible54 = "OK"
    End Select
End Function

Private Function LoadNordicHullDeductible(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullDeductible = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicHullDeductible = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullDeductible", Err.Number, Err.Description
    LoadNordicHullDeductible = False
End Function

Public Function CheckNordicHullDeductible35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullDeductible35 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicHullDeductible35 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullDeductible35 = "REVIEW"
        Case Else
            CheckNordicHullDeductible35 = "OK"
    End Select
End Function

Private Function LoadNordicHullDeductible2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_HULL_DEDUCTIBLE WHERE DEDUCTIBLE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicHullDeductible2 = False
    Else
        m_DeductibleNo = rs.Fields("DEDUCTIBLE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadNordicHullDeductible2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicHullDeductible2", Err.Number, Err.Description
    LoadNordicHullDeductible2 = False
End Function

Public Function CheckNordicHullDeductible79(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicHullDeductible79 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicHullDeductible79 = "REFER"
        Case cAmount > cLimit
            CheckNordicHullDeductible79 = "REVIEW"
        Case Else
            CheckNordicHullDeductible79 = "OK"
    End Select
End Function

