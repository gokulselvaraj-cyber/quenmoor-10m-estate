Attribute VB_Name = "modNordicBrokerInvoice"
Option Explicit

' Module modNordicBrokerInvoice - shared helpers for nordic broker invoice

Private Const MAX_NORDIC_BROKER_INVOIC As Long = 1000
Private m_InvoiceNo As String
Private m_BrokerRef As String
Private m_CreatedTs As String
Private m_PerilCode As String
Private m_Remarks As String
Private m_SurveyorRef As String
Private m_ReserveAmount As String
Private m_InsuredName As String

Public Function CheckNordicBrokerInvoice53(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerInvoice53 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicBrokerInvoice53 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerInvoice53 = "REVIEW"
        Case Else
            CheckNordicBrokerInvoice53 = "OK"
    End Select
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function FormatInvoiceNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo2 = ""
        Exit Function
    End If
    FormatInvoiceNo2 = Trim$(CStr(v))
End Function

Public Function CheckNordicBrokerInvoice40(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerInvoice40 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicBrokerInvoice40 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerInvoice40 = "REVIEW"
        Case Else
            CheckNordicBrokerInvoice40 = "OK"
    End Select
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function FormatReserveAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReserveAmount = ""
        Exit Function
    End If
    FormatReserveAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInvoiceNo3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo3 = ""
        Exit Function
    End If
    FormatInvoiceNo3 = Trim$(CStr(v))
End Function

Private Function LoadNordicBrokerInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        LoadNordicBrokerInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerInvoice", Err.Number, Err.Description
    LoadNordicBrokerInvoice = False
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

