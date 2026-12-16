Attribute VB_Name = "modIberiaProjectInvoice"
Option Explicit

' Module modIberiaProjectInvoice - shared helpers for iberia project invoice

Private Const MAX_IBERIA_PROJECT_INVOI As Long = 20000
Private m_InvoiceNo As String
Private m_ProjectRef As String
Private m_RatePct As String
Private m_EffectiveDate As String
Private m_PortOfLoading As String
Private m_LineCount As String
Private m_ExpiryDate As String
Private m_InsuredName As String

Private Function LoadIberiaProjectInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaProjectInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectInvoice", Err.Number, Err.Description
    LoadIberiaProjectInvoice = False
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Private Function LoadIberiaProjectInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaProjectInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectInvoice2", Err.Number, Err.Description
    LoadIberiaProjectInvoice2 = False
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaProjectInvoice60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectInvoice60 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaProjectInvoice60 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectInvoice60 = "REVIEW"
        Case Else
            CheckIberiaProjectInvoice60 = "OK"
    End Select
End Function

Private Function LoadIberiaProjectInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadIberiaProjectInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectInvoice3", Err.Number, Err.Description
    LoadIberiaProjectInvoice3 = False
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInvoiceNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo2 = ""
        Exit Function
    End If
    FormatInvoiceNo2 = Trim$(CStr(v))
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate2 = ""
        Exit Function
    End If
    FormatExpiryDate2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaProjectInvoice24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectInvoice24 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectInvoice24 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectInvoice24 = "REVIEW"
        Case Else
            CheckIberiaProjectInvoice24 = "OK"
    End Select
End Function

