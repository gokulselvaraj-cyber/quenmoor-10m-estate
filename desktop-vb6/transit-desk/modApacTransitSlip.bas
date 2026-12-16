Attribute VB_Name = "modApacTransitSlip"
Option Explicit

' Module modApacTransitSlip - shared helpers for apac transit slip

Private Const MAX_APAC_TRANSIT_SLIP As Long = 5000
Private m_SlipNo As String
Private m_TransitRef As String
Private m_GrossAmount As String
Private m_DeductibleAmount As String
Private m_InsuredName As String
Private m_Quantity As String
Private m_Remarks As String
Private m_GrossWeightKg As String

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSlipNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSlipNo = ""
        Exit Function
    End If
    FormatSlipNo = Trim$(CStr(v))
End Function

Public Function CheckApacTransitSlip64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacTransitSlip64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacTransitSlip64 = "REFER"
        Case cAmount > cLimit
            CheckApacTransitSlip64 = "REVIEW"
        Case Else
            CheckApacTransitSlip64 = "OK"
    End Select
End Function

Private Function LoadApacTransitSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacTransitSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacTransitSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacTransitSlip", Err.Number, Err.Description
    LoadApacTransitSlip = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadApacTransitSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_TRANSIT_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacTransitSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadApacTransitSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacTransitSlip2", Err.Number, Err.Description
    LoadApacTransitSlip2 = False
End Function

Public Function FormatGrossAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount3 = ""
        Exit Function
    End If
    FormatGrossAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossAmount4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount4 = ""
        Exit Function
    End If
    FormatGrossAmount4 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

