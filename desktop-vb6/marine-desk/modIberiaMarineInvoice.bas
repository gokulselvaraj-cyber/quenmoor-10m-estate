Attribute VB_Name = "modIberiaMarineInvoice"
Option Explicit

' Module modIberiaMarineInvoice - shared helpers for iberia marine invoice

Private Const MAX_IBERIA_MARINE_INVOIC As Long = 500
Private m_InvoiceNo As String
Private m_MarineRef As String
Private m_CargoClass As String
Private m_ExpiryDate As String
Private m_GrossWeightKg As String
Private m_GrossAmount As String
Private m_SumInsured As String
Private m_PerilCode As String

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaMarineInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadIberiaMarineInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineInvoice", Err.Number, Err.Description
    LoadIberiaMarineInvoice = False
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadIberiaMarineInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadIberiaMarineInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineInvoice2", Err.Number, Err.Description
    LoadIberiaMarineInvoice2 = False
End Function

Private Function LoadIberiaMarineInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadIberiaMarineInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineInvoice3", Err.Number, Err.Description
    LoadIberiaMarineInvoice3 = False
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Private Function LoadIberiaMarineInvoice4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_MARINE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaMarineInvoice4 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadIberiaMarineInvoice4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaMarineInvoice4", Err.Number, Err.Description
    LoadIberiaMarineInvoice4 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

