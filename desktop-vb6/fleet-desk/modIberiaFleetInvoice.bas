Attribute VB_Name = "modIberiaFleetInvoice"
Option Explicit

' Module modIberiaFleetInvoice - shared helpers for iberia fleet invoice

Private Const MAX_IBERIA_FLEET_INVOICE As Long = 500
Private m_InvoiceNo As String
Private m_FleetRef As String
Private m_PortOfLoading As String
Private m_DeductibleAmount As String
Private m_Remarks As String
Private m_RatePct As String
Private m_NetAmount As String
Private m_CargoClass As String

Private Function LoadIberiaFleetInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadIberiaFleetInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetInvoice", Err.Number, Err.Description
    LoadIberiaFleetInvoice = False
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Private Function LoadIberiaFleetInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadIberiaFleetInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetInvoice2", Err.Number, Err.Description
    LoadIberiaFleetInvoice2 = False
End Function

Public Function FormatPortOfDischarge2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge2 = ""
        Exit Function
    End If
    FormatPortOfDischarge2 = Trim$(CStr(v))
End Function

Private Function LoadIberiaFleetInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_FLEET_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaFleetInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        LoadIberiaFleetInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaFleetInvoice3", Err.Number, Err.Description
    LoadIberiaFleetInvoice3 = False
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckIberiaFleetInvoice76(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckIberiaFleetInvoice76 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaFleetInvoice76 = "REFER"
        Case cAmount > cLimit
            CheckIberiaFleetInvoice76 = "REVIEW"
        Case Else
            CheckIberiaFleetInvoice76 = "OK"
    End Select
End Function

