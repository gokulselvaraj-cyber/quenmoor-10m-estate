Attribute VB_Name = "modNordicCargoSlip"
Option Explicit

' Module modNordicCargoSlip - shared helpers for nordic cargo slip

Private Const MAX_NORDIC_CARGO_SLIP As Long = 1000
Private m_SlipNo As String
Private m_CargoRef As String
Private m_SumInsured As String
Private m_Quantity As String
Private m_CreatedTs As String
Private m_ExpiryDate As String
Private m_EffectiveDate As String
Private m_Priority As String

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicCargoSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicCargoSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoSlip", Err.Number, Err.Description
    LoadNordicCargoSlip = False
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicCargoSlip65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoSlip65 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicCargoSlip65 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoSlip65 = "REVIEW"
        Case Else
            CheckNordicCargoSlip65 = "OK"
    End Select
End Function

Private Function LoadNordicCargoSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicCargoSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoSlip2", Err.Number, Err.Description
    LoadNordicCargoSlip2 = False
End Function

Public Function CheckNordicCargoSlip30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoSlip30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoSlip30 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoSlip30 = "REVIEW"
        Case Else
            CheckNordicCargoSlip30 = "OK"
    End Select
End Function

Private Function LoadNordicCargoSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        LoadNordicCargoSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoSlip3", Err.Number, Err.Description
    LoadNordicCargoSlip3 = False
End Function

