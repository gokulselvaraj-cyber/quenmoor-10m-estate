Attribute VB_Name = "modIberiaOffshoreSlip"
Option Explicit

' Module modIberiaOffshoreSlip - shared helpers for iberia offshore slip

Private Const MAX_IBERIA_OFFSHORE_SLIP As Long = 20000
Private m_SlipNo As String
Private m_OffshoreRef As String
Private m_GrossWeightKg As String
Private m_SumInsured As String
Private m_CargoClass As String
Private m_TaxAmount As String
Private m_VoyageRef As String
Private m_NetAmount As String

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function CheckIberiaOffshoreSlip57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreSlip57 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaOffshoreSlip57 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreSlip57 = "REVIEW"
        Case Else
            CheckIberiaOffshoreSlip57 = "OK"
    End Select
End Function

Private Function LoadIberiaOffshoreSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadIberiaOffshoreSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreSlip", Err.Number, Err.Description
    LoadIberiaOffshoreSlip = False
End Function

Public Function FormatOffshoreRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef = ""
        Exit Function
    End If
    FormatOffshoreRef = Trim$(CStr(v))
End Function

Public Function FormatOffshoreRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatOffshoreRef2 = ""
        Exit Function
    End If
    FormatOffshoreRef2 = Trim$(CStr(v))
End Function

Public Function CheckIberiaOffshoreSlip35(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreSlip35 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaOffshoreSlip35 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreSlip35 = "REVIEW"
        Case Else
            CheckIberiaOffshoreSlip35 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading2 = ""
        Exit Function
    End If
    FormatPortOfLoading2 = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckIberiaOffshoreSlip81(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaOffshoreSlip81 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaOffshoreSlip81 = "REFER"
        Case cAmount > cLimit
            CheckIberiaOffshoreSlip81 = "REVIEW"
        Case Else
            CheckIberiaOffshoreSlip81 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadIberiaOffshoreSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_OFFSHORE_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaOffshoreSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadIberiaOffshoreSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaOffshoreSlip2", Err.Number, Err.Description
    LoadIberiaOffshoreSlip2 = False
End Function

