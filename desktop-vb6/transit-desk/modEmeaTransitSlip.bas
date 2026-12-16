Attribute VB_Name = "modEmeaTransitSlip"
Option Explicit

' Module modEmeaTransitSlip - shared helpers for emea transit slip

Private Const MAX_EMEA_TRANSIT_SLIP As Long = 500
Private m_SlipNo As String
Private m_TransitRef As String
Private m_Quantity As String
Private m_CargoClass As String
Private m_SumInsured As String
Private m_DeductibleAmount As String
Private m_GrossWeightKg As String
Private m_TaxAmount As String

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaTransitSlip17(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitSlip17 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitSlip17 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitSlip17 = "REVIEW"
        Case Else
            CheckEmeaTransitSlip17 = "OK"
    End Select
End Function

Public Function CheckEmeaTransitSlip51(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitSlip51 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaTransitSlip51 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitSlip51 = "REVIEW"
        Case Else
            CheckEmeaTransitSlip51 = "OK"
    End Select
End Function

Private Function LoadEmeaTransitSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadEmeaTransitSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitSlip", Err.Number, Err.Description
    LoadEmeaTransitSlip = False
End Function

Private Function LoadEmeaTransitSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadEmeaTransitSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitSlip2", Err.Number, Err.Description
    LoadEmeaTransitSlip2 = False
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

