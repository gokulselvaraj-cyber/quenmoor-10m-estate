Attribute VB_Name = "modAmerCargoInvoice"
Option Explicit

' Module modAmerCargoInvoice - shared helpers for amer cargo invoice

Private Const MAX_AMER_CARGO_INVOICE As Long = 20000
Private m_InvoiceNo As String
Private m_CargoRef As String
Private m_ApprovedFlag As String
Private m_Quantity As String
Private m_PortOfDischarge As String
Private m_CreatedBy As String
Private m_ExpiryDate As String
Private m_PerilCode As String

Private Function LoadAmerCargoInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoInvoice", Err.Number, Err.Description
    LoadAmerCargoInvoice = False
End Function

Private Function LoadAmerCargoInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoInvoice2", Err.Number, Err.Description
    LoadAmerCargoInvoice2 = False
End Function

Private Function LoadAmerCargoInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoInvoice3", Err.Number, Err.Description
    LoadAmerCargoInvoice3 = False
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Private Function LoadAmerCargoInvoice4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerCargoInvoice4 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        LoadAmerCargoInvoice4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerCargoInvoice4", Err.Number, Err.Description
    LoadAmerCargoInvoice4 = False
End Function

