Attribute VB_Name = "modApacHullInvoice"
Option Explicit

' Module modApacHullInvoice - shared helpers for apac hull invoice

Private Const MAX_APAC_HULL_INVOICE As Long = 5000
Private m_InvoiceNo As String
Private m_HullRef As String
Private m_ExpiryDate As String
Private m_CurrencyCode As String
Private m_InsuredName As String
Private m_VesselName As String
Private m_Remarks As String
Private m_CancelledFlag As String

Public Function CheckApacHullInvoice64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacHullInvoice64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullInvoice64 = "REFER"
        Case cAmount > cLimit
            CheckApacHullInvoice64 = "REVIEW"
        Case Else
            CheckApacHullInvoice64 = "OK"
    End Select
End Function

Public Function CheckApacHullInvoice88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacHullInvoice88 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullInvoice88 = "REFER"
        Case cAmount > cLimit
            CheckApacHullInvoice88 = "REVIEW"
        Case Else
            CheckApacHullInvoice88 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadApacHullInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacHullInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullInvoice", Err.Number, Err.Description
    LoadApacHullInvoice = False
End Function

Public Function CheckApacHullInvoice77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacHullInvoice77 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacHullInvoice77 = "REFER"
        Case cAmount > cLimit
            CheckApacHullInvoice77 = "REVIEW"
        Case Else
            CheckApacHullInvoice77 = "OK"
    End Select
End Function

Public Function CheckApacHullInvoice24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacHullInvoice24 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacHullInvoice24 = "REFER"
        Case cAmount > cLimit
            CheckApacHullInvoice24 = "REVIEW"
        Case Else
            CheckApacHullInvoice24 = "OK"
    End Select
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadApacHullInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacHullInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullInvoice2", Err.Number, Err.Description
    LoadApacHullInvoice2 = False
End Function

Private Function LoadApacHullInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacHullInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullInvoice3", Err.Number, Err.Description
    LoadApacHullInvoice3 = False
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Private Function LoadApacHullInvoice4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacHullInvoice4 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadApacHullInvoice4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacHullInvoice4", Err.Number, Err.Description
    LoadApacHullInvoice4 = False
End Function

