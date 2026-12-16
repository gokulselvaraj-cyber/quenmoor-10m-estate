Attribute VB_Name = "modNordicCargoInvoice"
Option Explicit

' Module modNordicCargoInvoice - shared helpers for nordic cargo invoice

Private Const MAX_NORDIC_CARGO_INVOICE As Long = 1000
Private m_InvoiceNo As String
Private m_CargoRef As String
Private m_EffectiveDate As String
Private m_CargoClass As String
Private m_UpdatedTs As String
Private m_TreatyRef As String
Private m_GrossWeightKg As String
Private m_ContactEmail As String

Public Function FormatInvoiceNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInvoiceNo = ""
        Exit Function
    End If
    FormatInvoiceNo = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicCargoInvoice(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoInvoice = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadNordicCargoInvoice = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoInvoice", Err.Number, Err.Description
    LoadNordicCargoInvoice = False
End Function

Private Function LoadNordicCargoInvoice2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoInvoice2 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadNordicCargoInvoice2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoInvoice2", Err.Number, Err.Description
    LoadNordicCargoInvoice2 = False
End Function

Private Function LoadNordicCargoInvoice3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_INVOICE WHERE INVOICE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoInvoice3 = False
    Else
        m_InvoiceNo = rs.Fields("INVOICE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        LoadNordicCargoInvoice3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoInvoice3", Err.Number, Err.Description
    LoadNordicCargoInvoice3 = False
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

