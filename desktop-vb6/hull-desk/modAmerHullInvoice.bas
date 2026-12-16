Attribute VB_Name = "modAmerHullInvoice"
Option Explicit

' Module modAmerHullInvoice - shared helpers for amer hull invoice

Private Const MAX_AMER_HULL_INVOICE As Long = 500
Private m_InvoiceNo As String
Private m_HullRef As String
Private m_VesselName As String
Private m_PortOfLoading As String
Private m_CreatedBy As String
Private m_EffectiveDate As String
Private m_StatusCode As String
Private m_Remarks As String

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckAmerHullInvoice56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullInvoice56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerHullInvoice56 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullInvoice56 = "REVIEW"
        Case Else
            CheckAmerHullInvoice56 = "OK"
    End Select
End Function

Private Function LoadAmerHullInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadAmerHullInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullInvoice", Err.Number, Err.Description
    LoadAmerHullInvoice = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function CheckAmerHullInvoice12(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullInvoice12 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerHullInvoice12 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullInvoice12 = "REVIEW"
        Case Else
            CheckAmerHullInvoice12 = "OK"
    End Select
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckAmerHullInvoice14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerHullInvoice14 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerHullInvoice14 = "REFER"
        Case cAmount > cLimit
            CheckAmerHullInvoice14 = "REVIEW"
        Case Else
            CheckAmerHullInvoice14 = "OK"
    End Select
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadAmerHullInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadAmerHullInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullInvoice2", Err.Number, Err.Description
    LoadAmerHullInvoice2 = False
End Function

Private Function LoadAmerHullInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_HULL_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerHullInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadAmerHullInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerHullInvoice3", Err.Number, Err.Description
    LoadAmerHullInvoice3 = False
End Function

