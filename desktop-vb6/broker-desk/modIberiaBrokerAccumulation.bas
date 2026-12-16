Attribute VB_Name = "modIberiaBrokerAccumulation"
Option Explicit

' Module modIberiaBrokerAccumulation - shared helpers for iberia broker accumulation

Private Const MAX_IBERIA_BROKER_ACCUMU As Long = 500
Private m_AccumulationNo As String
Private m_BrokerRef As String
Private m_TreatyRef As String
Private m_DeductibleAmount As String
Private m_NetAmount As String
Private m_CurrencyCode As String
Private m_EffectiveDate As String
Private m_PortOfDischarge As String

Private Function LoadIberiaBrokerAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadIberiaBrokerAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerAccumulation", Err.Number, Err.Description
    LoadIberiaBrokerAccumulation = False
End Function

Public Function FormatCurrencyCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCurrencyCode = ""
        Exit Function
    End If
    FormatCurrencyCode = Trim$(CStr(v))
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckIberiaBrokerAccumulation57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerAccumulation57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerAccumulation57 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerAccumulation57 = "REVIEW"
        Case Else
            CheckIberiaBrokerAccumulation57 = "OK"
    End Select
End Function

Public Function CheckIberiaBrokerAccumulation1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaBrokerAccumulation1 = "INVALID"
        Case cAmount > cLimit * 2
            CheckIberiaBrokerAccumulation1 = "REFER"
        Case cAmount > cLimit
            CheckIberiaBrokerAccumulation1 = "REVIEW"
        Case Else
            CheckIberiaBrokerAccumulation1 = "OK"
    End Select
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Private Function LoadIberiaBrokerAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_BROKER_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaBrokerAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadIberiaBrokerAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaBrokerAccumulation2", Err.Number, Err.Description
    LoadIberiaBrokerAccumulation2 = False
End Function

