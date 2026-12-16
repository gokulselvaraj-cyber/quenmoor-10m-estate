Attribute VB_Name = "modApacProjectInvoice"
Option Explicit

' Module modApacProjectInvoice - shared helpers for apac project invoice

Private Const MAX_APAC_PROJECT_INVOICE As Long = 20000
Private m_InvoiceNo As String
Private m_ProjectRef As String
Private m_GrossAmount As String
Private m_PortOfDischarge As String
Private m_RatePct As String
Private m_Remarks As String
Private m_StatusCode As String
Private m_CreatedBy As String

Public Function CheckApacProjectInvoice60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectInvoice60 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacProjectInvoice60 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectInvoice60 = "REVIEW"
        Case Else
            CheckApacProjectInvoice60 = "OK"
    End Select
End Function

Public Function CheckApacProjectInvoice70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacProjectInvoice70 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacProjectInvoice70 = "REFER"
        Case cAmount > cLimit
            CheckApacProjectInvoice70 = "REVIEW"
        Case Else
            CheckApacProjectInvoice70 = "OK"
    End Select
End Function

Private Function LoadApacProjectInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacProjectInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectInvoice", Err.Number, Err.Description
    LoadApacProjectInvoice = False
End Function

Private Function LoadApacProjectInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacProjectInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectInvoice2", Err.Number, Err.Description
    LoadApacProjectInvoice2 = False
End Function

Private Function LoadApacProjectInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacProjectInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectInvoice3", Err.Number, Err.Description
    LoadApacProjectInvoice3 = False
End Function

Private Function LoadApacProjectInvoice4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacProjectInvoice4 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadApacProjectInvoice4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacProjectInvoice4", Err.Number, Err.Description
    LoadApacProjectInvoice4 = False
End Function

