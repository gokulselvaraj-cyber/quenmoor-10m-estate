Attribute VB_Name = "modTransitAccumulation"
Option Explicit

' Module modTransitAccumulation - shared helpers for transit accumulation

Private Const MAX_TRANSIT_ACCUMULATION As Long = 1000
Private m_AccumulationNo As String
Private m_TransitRef As String
Private m_LineCount As String
Private m_BrokerRef As String
Private m_CountryCode As String
Private m_ReserveAmount As String
Private m_Remarks As String
Private m_GrossWeightKg As String

Private Function LoadTransitAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM TRANSIT_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadTransitAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_TransitRef = rs.Fields("TRANSIT_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        LoadTransitAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadTransitAccumulation", Err.Number, Err.Description
    LoadTransitAccumulation = False
End Function

Public Function CheckTransitAccumulation30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckTransitAccumulation30 = "INVALID"
        Case cAmount > cLimit * 5
            CheckTransitAccumulation30 = "REFER"
        Case cAmount > cLimit
            CheckTransitAccumulation30 = "REVIEW"
        Case Else
            CheckTransitAccumulation30 = "OK"
    End Select
End Function

Public Function CheckTransitAccumulation80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckTransitAccumulation80 = "INVALID"
        Case cAmount > cLimit * 2
            CheckTransitAccumulation80 = "REFER"
        Case cAmount > cLimit
            CheckTransitAccumulation80 = "REVIEW"
        Case Else
            CheckTransitAccumulation80 = "OK"
    End Select
End Function

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Public Function CheckTransitAccumulation18(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckTransitAccumulation18 = "INVALID"
        Case cAmount > cLimit * 5
            CheckTransitAccumulation18 = "REFER"
        Case cAmount > cLimit
            CheckTransitAccumulation18 = "REVIEW"
        Case Else
            CheckTransitAccumulation18 = "OK"
    End Select
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

