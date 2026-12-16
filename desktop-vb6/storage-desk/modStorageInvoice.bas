Attribute VB_Name = "modStorageInvoice"
Option Explicit

' Module modStorageInvoice - shared helpers for storage invoice

Private Const MAX_STORAGE_INVOICE As Long = 5000
Private m_InvoiceNo As String
Private m_StorageRef As String
Private m_RatePct As String
Private m_LineCount As String
Private m_GrossWeightKg As String
Private m_SurveyorRef As String
Private m_InsuredName As String
Private m_Remarks As String

Public Function CheckStorageInvoice42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckStorageInvoice42 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageInvoice42 = "REFER"
        Case cAmount > cLimit
            CheckStorageInvoice42 = "REVIEW"
        Case Else
            CheckStorageInvoice42 = "OK"
    End Select
End Function

Public Function CheckStorageInvoice8(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckStorageInvoice8 = "INVALID"
        Case cAmount > cLimit * 5
            CheckStorageInvoice8 = "REFER"
        Case cAmount > cLimit
            CheckStorageInvoice8 = "REVIEW"
        Case Else
            CheckStorageInvoice8 = "OK"
    End Select
End Function

Private Function LoadStorageInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadStorageInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadStorageInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadStorageInvoice", Err.Number, Err.Description
    LoadStorageInvoice = False
End Function

Public Function CheckStorageInvoice83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckStorageInvoice83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckStorageInvoice83 = "REFER"
        Case cAmount > cLimit
            CheckStorageInvoice83 = "REVIEW"
        Case Else
            CheckStorageInvoice83 = "OK"
    End Select
End Function

Private Function LoadStorageInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadStorageInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadStorageInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadStorageInvoice2", Err.Number, Err.Description
    LoadStorageInvoice2 = False
End Function

Public Function CheckStorageInvoice34(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckStorageInvoice34 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageInvoice34 = "REFER"
        Case cAmount > cLimit
            CheckStorageInvoice34 = "REVIEW"
        Case Else
            CheckStorageInvoice34 = "OK"
    End Select
End Function

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatStorageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef2 = ""
        Exit Function
    End If
    FormatStorageRef2 = Trim$(CStr(v))
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

