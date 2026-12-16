Attribute VB_Name = "modAmerBrokerInvoice"
Option Explicit

' Module modAmerBrokerInvoice - shared helpers for amer broker invoice

Private Const MAX_AMER_BROKER_INVOICE As Long = 500
Private m_InvoiceNo As String
Private m_BrokerRef As String
Private m_DeductibleAmount As String
Private m_SettlementDate As String
Private m_StatusCode As String
Private m_InsuredName As String
Private m_GrossAmount As String
Private m_CreatedTs As String

Private Function LoadAmerBrokerInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerBrokerInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerInvoice", Err.Number, Err.Description
    LoadAmerBrokerInvoice = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadAmerBrokerInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_BROKER_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerBrokerInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerBrokerInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerBrokerInvoice2", Err.Number, Err.Description
    LoadAmerBrokerInvoice2 = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckAmerBrokerInvoice11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerBrokerInvoice11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerBrokerInvoice11 = "REFER"
        Case cAmount > cLimit
            CheckAmerBrokerInvoice11 = "REVIEW"
        Case Else
            CheckAmerBrokerInvoice11 = "OK"
    End Select
End Function

