Attribute VB_Name = "modIberiaHullInvoice"
Option Explicit

' Module modIberiaHullInvoice - shared helpers for iberia hull invoice

Private Const MAX_IBERIA_HULL_INVOICE As Long = 5000
Private m_InvoiceNo As String
Private m_HullRef As String
Private m_CountryCode As String
Private m_TaxAmount As String
Private m_CancelledFlag As String
Private m_Remarks As String
Private m_EffectiveDate As String
Private m_ExpiryDate As String

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function CheckIberiaHullInvoice92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullInvoice92 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaHullInvoice92 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullInvoice92 = "REVIEW"
        Case Else
            CheckIberiaHullInvoice92 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag2 = ""
        Exit Function
    End If
    FormatCancelledFlag2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaHullInvoice13(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaHullInvoice13 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaHullInvoice13 = "REFER"
        Case cAmount > cLimit
            CheckIberiaHullInvoice13 = "REVIEW"
        Case Else
            CheckIberiaHullInvoice13 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadIberiaHullInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaHullInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadIberiaHullInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaHullInvoice", Err.Number, Err.Description
    LoadIberiaHullInvoice = False
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

