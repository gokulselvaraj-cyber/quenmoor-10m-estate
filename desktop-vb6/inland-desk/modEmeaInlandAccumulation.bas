Attribute VB_Name = "modEmeaInlandAccumulation"
Option Explicit

' Module modEmeaInlandAccumulation - shared helpers for emea inland accumulation

Private Const MAX_EMEA_INLAND_ACCUMULA As Long = 1000
Private m_AccumulationNo As String
Private m_InlandRef As String
Private m_ReserveAmount As String
Private m_LienFlag As String
Private m_BrokerRef As String
Private m_Quantity As String
Private m_SumInsured As String
Private m_CurrencyCode As String

Public Function FormatLienFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLienFlag = ""
        Exit Function
    End If
    FormatLienFlag = Trim$(CStr(v))
End Function

Public Function CheckEmeaInlandAccumulation75(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandAccumulation75 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandAccumulation75 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandAccumulation75 = "REVIEW"
        Case Else
            CheckEmeaInlandAccumulation75 = "OK"
    End Select
End Function

Public Function CheckEmeaInlandAccumulation65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandAccumulation65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandAccumulation65 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandAccumulation65 = "REVIEW"
        Case Else
            CheckEmeaInlandAccumulation65 = "OK"
    End Select
End Function

Private Function LoadEmeaInlandAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_INLAND_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaInlandAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadEmeaInlandAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaInlandAccumulation", Err.Number, Err.Description
    LoadEmeaInlandAccumulation = False
End Function

Public Function CheckEmeaInlandAccumulation64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandAccumulation64 = "INVALID"
        Case cAmount > cLimit * 5
            CheckEmeaInlandAccumulation64 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandAccumulation64 = "REVIEW"
        Case Else
            CheckEmeaInlandAccumulation64 = "OK"
    End Select
End Function

Public Function CheckEmeaInlandAccumulation7(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandAccumulation7 = "INVALID"
        Case cAmount > cLimit * 2
            CheckEmeaInlandAccumulation7 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandAccumulation7 = "REVIEW"
        Case Else
            CheckEmeaInlandAccumulation7 = "OK"
    End Select
End Function

Public Function CheckEmeaInlandAccumulation37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckEmeaInlandAccumulation37 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaInlandAccumulation37 = "REFER"
        Case cAmount > cLimit
            CheckEmeaInlandAccumulation37 = "REVIEW"
        Case Else
            CheckEmeaInlandAccumulation37 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

