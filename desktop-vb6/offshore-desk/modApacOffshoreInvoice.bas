Attribute VB_Name = "modApacOffshoreInvoice"
Option Explicit

' Module modApacOffshoreInvoice - shared helpers for apac offshore invoice

Private Const MAX_APAC_OFFSHORE_INVOIC As Long = 20000
Private m_InvoiceNo As String
Private m_OffshoreRef As String
Private m_UpdatedTs As String
Private m_RatePct As String
Private m_CargoClass As String
Private m_Remarks As String
Private m_ContactEmail As String
Private m_ReserveAmount As String

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacOffshoreInvoice48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreInvoice48 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreInvoice48 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreInvoice48 = "REVIEW"
        Case Else
            CheckApacOffshoreInvoice48 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacOffshoreInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadApacOffshoreInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreInvoice", Err.Number, Err.Description
    LoadApacOffshoreInvoice = False
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacOffshoreInvoice99(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreInvoice99 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacOffshoreInvoice99 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreInvoice99 = "REVIEW"
        Case Else
            CheckApacOffshoreInvoice99 = "OK"
    End Select
End Function

Private Function LoadApacOffshoreInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadApacOffshoreInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreInvoice2", Err.Number, Err.Description
    LoadApacOffshoreInvoice2 = False
End Function

