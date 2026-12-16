Attribute VB_Name = "modNordicBrokerRoute"
Option Explicit

' Module modNordicBrokerRoute - shared helpers for nordic broker route

Private Const MAX_NORDIC_BROKER_ROUTE As Long = 1000
Private m_RouteNo As String
Private m_BrokerRef As String
Private m_InsuredName As String
Private m_GrossAmount As String
Private m_VoyageRef As String
Private m_NetAmount As String
Private m_DeductibleAmount As String
Private m_SumInsured As String

Public Function FormatBrokerRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatBrokerRef = ""
        Exit Function
    End If
    FormatBrokerRef = Trim$(CStr(v))
End Function

Public Function CheckNordicBrokerRoute73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerRoute73 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicBrokerRoute73 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerRoute73 = "REVIEW"
        Case Else
            CheckNordicBrokerRoute73 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicBrokerRoute3(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerRoute3 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicBrokerRoute3 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerRoute3 = "REVIEW"
        Case Else
            CheckNordicBrokerRoute3 = "OK"
    End Select
End Function

Private Function LoadNordicBrokerRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_BROKER_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicBrokerRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicBrokerRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicBrokerRoute", Err.Number, Err.Description
    LoadNordicBrokerRoute = False
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicBrokerRoute86(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerRoute86 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicBrokerRoute86 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerRoute86 = "REVIEW"
        Case Else
            CheckNordicBrokerRoute86 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicBrokerRoute92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicBrokerRoute92 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicBrokerRoute92 = "REFER"
        Case cAmount > cLimit
            CheckNordicBrokerRoute92 = "REVIEW"
        Case Else
            CheckNordicBrokerRoute92 = "OK"
    End Select
End Function

