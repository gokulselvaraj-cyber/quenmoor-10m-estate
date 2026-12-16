Attribute VB_Name = "modInlandSlip"
Option Explicit

' Module modInlandSlip - shared helpers for inland slip

Private Const MAX_INLAND_SLIP As Long = 1000
Private m_SlipNo As String
Private m_InlandRef As String
Private m_TaxAmount As String
Private m_NetAmount As String
Private m_CargoClass As String
Private m_PortOfDischarge As String
Private m_CountryCode As String
Private m_DeductibleAmount As String

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function CheckInlandSlip84(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckInlandSlip84 = "INVALID"
        Case cAmount > cLimit * 3
            CheckInlandSlip84 = "REFER"
        Case cAmount > cLimit
            CheckInlandSlip84 = "REVIEW"
        Case Else
            CheckInlandSlip84 = "OK"
    End Select
End Function

Private Function LoadInlandSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSlip", Err.Number, Err.Description
    LoadInlandSlip = False
End Function

Public Function CheckInlandSlip48(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckInlandSlip48 = "INVALID"
        Case cAmount > cLimit * 3
            CheckInlandSlip48 = "REFER"
        Case cAmount > cLimit
            CheckInlandSlip48 = "REVIEW"
        Case Else
            CheckInlandSlip48 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadInlandSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSlip2", Err.Number, Err.Description
    LoadInlandSlip2 = False
End Function

Public Function FormatInlandRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInlandRef = ""
        Exit Function
    End If
    FormatInlandRef = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadInlandSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadInlandSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadInlandSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadInlandSlip3", Err.Number, Err.Description
    LoadInlandSlip3 = False
End Function

