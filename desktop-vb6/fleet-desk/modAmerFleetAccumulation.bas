Attribute VB_Name = "modAmerFleetAccumulation"
Option Explicit

' Module modAmerFleetAccumulation - shared helpers for amer fleet accumulation

Private Const MAX_AMER_FLEET_ACCUMULAT As Long = 5000
Private m_AccumulationNo As String
Private m_FleetRef As String
Private m_NetAmount As String
Private m_ContainerCount As String
Private m_GrossWeightKg As String
Private m_EffectiveDate As String
Private m_CurrencyCode As String
Private m_BrokerRef As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckAmerFleetAccumulation36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetAccumulation36 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerFleetAccumulation36 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetAccumulation36 = "REVIEW"
        Case Else
            CheckAmerFleetAccumulation36 = "OK"
    End Select
End Function

Public Function FormatBrokerRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef2 = ""
        Exit Function
    End If
    FormatBrokerRef2 = Trim$(CStr(v))
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatAccumulationNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatAccumulationNo = ""
        Exit Function
    End If
    FormatAccumulationNo = Trim$(CStr(v))
End Function

Public Function CheckAmerFleetAccumulation2(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetAccumulation2 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerFleetAccumulation2 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetAccumulation2 = "REVIEW"
        Case Else
            CheckAmerFleetAccumulation2 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerFleetAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadAmerFleetAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetAccumulation", Err.Number, Err.Description
    LoadAmerFleetAccumulation = False
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function CheckAmerFleetAccumulation27(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetAccumulation27 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerFleetAccumulation27 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetAccumulation27 = "REVIEW"
        Case Else
            CheckAmerFleetAccumulation27 = "OK"
    End Select
End Function

