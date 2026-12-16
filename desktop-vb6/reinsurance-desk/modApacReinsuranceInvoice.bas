Attribute VB_Name = "modApacReinsuranceInvoice"
Option Explicit

' Module modApacReinsuranceInvoice - shared helpers for apac reinsurance invoice

Private Const MAX_APAC_REINSURANCE_INV As Long = 1000
Private m_InvoiceNo As String
Private m_ReinsuranceRef As String
Private m_ContainerCount As String
Private m_CancelledFlag As String
Private m_LineCount As String
Private m_Remarks As String
Private m_TreatyRef As String
Private m_LienFlag As String

Public Function FormatReinsuranceRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReinsuranceRef = ""
        Exit Function
    End If
    FormatReinsuranceRef = Trim$(CStr(v))
End Function

Private Function LoadApacReinsuranceInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacReinsuranceInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceInvoice", Err.Number, Err.Description
    LoadApacReinsuranceInvoice = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Private Function LoadApacReinsuranceInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacReinsuranceInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceInvoice2", Err.Number, Err.Description
    LoadApacReinsuranceInvoice2 = False
End Function

Public Function CheckApacReinsuranceInvoice86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceInvoice86 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceInvoice86 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceInvoice86 = "REVIEW"
        Case Else
            CheckApacReinsuranceInvoice86 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Private Function LoadApacReinsuranceInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacReinsuranceInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceInvoice3", Err.Number, Err.Description
    LoadApacReinsuranceInvoice3 = False
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function CheckApacReinsuranceInvoice81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacReinsuranceInvoice81 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacReinsuranceInvoice81 = "REFER"
        Case cAmount > cLimit
            CheckApacReinsuranceInvoice81 = "REVIEW"
        Case Else
            CheckApacReinsuranceInvoice81 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Private Function LoadApacReinsuranceInvoice4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_REINSURANCE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacReinsuranceInvoice4 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ReinsuranceRef = rs.Fields("REINSURANCE_REF").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadApacReinsuranceInvoice4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacReinsuranceInvoice4", Err.Number, Err.Description
    LoadApacReinsuranceInvoice4 = False
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatRemarks2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks2 = ""
        Exit Function
    End If
    FormatRemarks2 = Trim$(CStr(v))
End Function

