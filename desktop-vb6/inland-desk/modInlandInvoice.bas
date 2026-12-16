Attribute VB_Name = "modInlandInvoice"
Option Explicit

' Module modInlandInvoice - shared helpers for inland invoice

Private Const MAX_INLAND_INVOICE As Long = 20000
Private m_InvoiceNo As String
Private m_InlandRef As String
Private m_CreatedTs As String
Private m_NetAmount As String
Private m_GrossAmount As String
Private m_Quantity As String
Private m_PortOfDischarge As String
Private m_InsuredName As String

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function CheckInlandInvoice11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckInlandInvoice11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandInvoice11 = "REFER"
        Case cAmount > cLimit
            CheckInlandInvoice11 = "REVIEW"
        Case Else
            CheckInlandInvoice11 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge2 = ""
        Exit Function
    End If
    FormatPortOfDischarge2 = Trim$(CStr(v))
End Function

Public Function CheckInlandInvoice26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckInlandInvoice26 = "INVALID"
        Case cAmount > cLimit * 5
            CheckInlandInvoice26 = "REFER"
        Case cAmount > cLimit
            CheckInlandInvoice26 = "REVIEW"
        Case Else
            CheckInlandInvoice26 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Private Function LoadInlandInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadInlandInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandInvoice", Err.Number, Err.Description
    LoadInlandInvoice = False
End Function

Private Function LoadInlandInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadInlandInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandInvoice2", Err.Number, Err.Description
    LoadInlandInvoice2 = False
End Function

Private Function LoadInlandInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadInlandInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandInvoice3", Err.Number, Err.Description
    LoadInlandInvoice3 = False
End Function

