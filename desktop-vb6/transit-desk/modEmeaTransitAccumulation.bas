Attribute VB_Name = "modEmeaTransitAccumulation"
Option Explicit

' Module modEmeaTransitAccumulation - shared helpers for emea transit accumulation

Private Const MAX_EMEA_TRANSIT_ACCUMUL As Long = 20000
Private m_AccumulationNo As String
Private m_TransitRef As String
Private m_GrossAmount As String
Private m_BrokerRef As String
Private m_CurrencyCode As String
Private m_StatusCode As String
Private m_Quantity As String
Private m_NetAmount As String

Public Function CheckEmeaTransitAccumulation59(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckEmeaTransitAccumulation59 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaTransitAccumulation59 = "REFER"
        Case cAmount > cLimit
            CheckEmeaTransitAccumulation59 = "REVIEW"
        Case Else
            CheckEmeaTransitAccumulation59 = "OK"
    End Select
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadEmeaTransitAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitAccumulation", Err.Number, Err.Description
    LoadEmeaTransitAccumulation = False
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Private Function LoadEmeaTransitAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadEmeaTransitAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitAccumulation2", Err.Number, Err.Description
    LoadEmeaTransitAccumulation2 = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadEmeaTransitAccumulation3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaTransitAccumulation3 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadEmeaTransitAccumulation3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaTransitAccumulation3", Err.Number, Err.Description
    LoadEmeaTransitAccumulation3 = False
End Function

