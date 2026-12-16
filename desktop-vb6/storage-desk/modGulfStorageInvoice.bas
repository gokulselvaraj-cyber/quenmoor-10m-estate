Attribute VB_Name = "modGulfStorageInvoice"
Option Explicit

' Module modGulfStorageInvoice - shared helpers for gulf storage invoice

Private Const MAX_GULF_STORAGE_INVOICE As Long = 1000
Private m_InvoiceNo As String
Private m_StorageRef As String
Private m_Quantity As String
Private m_DeductibleAmount As String
Private m_Remarks As String
Private m_CountryCode As String
Private m_VesselName As String
Private m_ContactEmail As String

Private Function LoadGulfStorageInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfStorageInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadGulfStorageInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfStorageInvoice", Err.Number, Err.Description
    LoadGulfStorageInvoice = False
End Function

Public Function CheckGulfStorageInvoice6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckGulfStorageInvoice6 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfStorageInvoice6 = "REFER"
        Case cAmount > cLimit
            CheckGulfStorageInvoice6 = "REVIEW"
        Case Else
            CheckGulfStorageInvoice6 = "OK"
    End Select
End Function

Public Function CheckGulfStorageInvoice60(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckGulfStorageInvoice60 = "INVALID"
        Case cAmount > cLimit * 3
            CheckGulfStorageInvoice60 = "REFER"
        Case cAmount > cLimit
            CheckGulfStorageInvoice60 = "REVIEW"
        Case Else
            CheckGulfStorageInvoice60 = "OK"
    End Select
End Function

Public Function CheckGulfStorageInvoice92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckGulfStorageInvoice92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckGulfStorageInvoice92 = "REFER"
        Case cAmount > cLimit
            CheckGulfStorageInvoice92 = "REVIEW"
        Case Else
            CheckGulfStorageInvoice92 = "OK"
    End Select
End Function

Private Function LoadGulfStorageInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfStorageInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadGulfStorageInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfStorageInvoice2", Err.Number, Err.Description
    LoadGulfStorageInvoice2 = False
End Function

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Private Function LoadGulfStorageInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM GULF_STORAGE_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadGulfStorageInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadGulfStorageInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadGulfStorageInvoice3", Err.Number, Err.Description
    LoadGulfStorageInvoice3 = False
End Function

