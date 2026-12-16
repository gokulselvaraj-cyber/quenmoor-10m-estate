Attribute VB_Name = "modIberiaLiabilityInvoice"
Option Explicit

' Module modIberiaLiabilityInvoice - shared helpers for iberia liability invoice

Private Const MAX_IBERIA_LIABILITY_INV As Long = 500
Private m_InvoiceNo As String
Private m_LiabilityRef As String
Private m_TreatyRef As String
Private m_VoyageRef As String
Private m_PortOfLoading As String
Private m_PerilCode As String
Private m_GrossAmount As String
Private m_CargoClass As String

Private Function LoadIberiaLiabilityInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadIberiaLiabilityInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityInvoice", Err.Number, Err.Description
    LoadIberiaLiabilityInvoice = False
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef2 = ""
        Exit Function
    End If
    FormatTreatyRef2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaLiabilityInvoice98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityInvoice98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityInvoice98 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityInvoice98 = "REVIEW"
        Case Else
            CheckIberiaLiabilityInvoice98 = "OK"
    End Select
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function CheckIberiaLiabilityInvoice92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityInvoice92 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityInvoice92 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityInvoice92 = "REVIEW"
        Case Else
            CheckIberiaLiabilityInvoice92 = "OK"
    End Select
End Function

Public Function CheckIberiaLiabilityInvoice24(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaLiabilityInvoice24 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaLiabilityInvoice24 = "REFER"
        Case cAmount > cLimit
            CheckIberiaLiabilityInvoice24 = "REVIEW"
        Case Else
            CheckIberiaLiabilityInvoice24 = "OK"
    End Select
End Function

Private Function LoadIberiaLiabilityInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_LIABILITY_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaLiabilityInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadIberiaLiabilityInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaLiabilityInvoice2", Err.Number, Err.Description
    LoadIberiaLiabilityInvoice2 = False
End Function

