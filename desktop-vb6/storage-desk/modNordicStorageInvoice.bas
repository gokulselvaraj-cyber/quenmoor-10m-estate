Attribute VB_Name = "modNordicStorageInvoice"
Option Explicit

' Module modNordicStorageInvoice - shared helpers for nordic storage invoice

Private Const MAX_NORDIC_STORAGE_INVOI As Long = 500
Private m_InvoiceNo As String
Private m_StorageRef As String
Private m_Quantity As String
Private m_UpdatedTs As String
Private m_SurveyorRef As String
Private m_ExpiryDate As String
Private m_Priority As String
Private m_TaxAmount As String

Private Function LoadNordicStorageInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicStorageInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageInvoice", Err.Number, Err.Description
    LoadNordicStorageInvoice = False
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicStorageInvoice56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageInvoice56 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicStorageInvoice56 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageInvoice56 = "REVIEW"
        Case Else
            CheckNordicStorageInvoice56 = "OK"
    End Select
End Function

Private Function LoadNordicStorageInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicStorageInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageInvoice2", Err.Number, Err.Description
    LoadNordicStorageInvoice2 = False
End Function

Public Function CheckNordicStorageInvoice74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageInvoice74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageInvoice74 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageInvoice74 = "REVIEW"
        Case Else
            CheckNordicStorageInvoice74 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatInvoiceNo2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo2 = ""
        Exit Function
    End If
    FormatInvoiceNo2 = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Private Function LoadNordicStorageInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicStorageInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadNordicStorageInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicStorageInvoice3", Err.Number, Err.Description
    LoadNordicStorageInvoice3 = False
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Public Function CheckNordicStorageInvoice26(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicStorageInvoice26 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicStorageInvoice26 = "REFER"
        Case cAmount > cLimit
            CheckNordicStorageInvoice26 = "REVIEW"
        Case Else
            CheckNordicStorageInvoice26 = "OK"
    End Select
End Function

