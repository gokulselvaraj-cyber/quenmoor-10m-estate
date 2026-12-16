Attribute VB_Name = "modMarineRoute"
Option Explicit

' Module modMarineRoute - shared helpers for marine route

Private Const MAX_MARINE_ROUTE As Long = 5000
Private m_RouteNo As String
Private m_MarineRef As String
Private m_SumInsured As String
Private m_VoyageRef As String
Private m_SettlementDate As String
Private m_DeductibleAmount As String
Private m_EffectiveDate As String
Private m_NetAmount As String

Public Function CheckMarineRoute28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckMarineRoute28 = "INVALID"
        Case cAmount > cLimit * 5
            CheckMarineRoute28 = "REFER"
        Case cAmount > cLimit
            CheckMarineRoute28 = "REVIEW"
        Case Else
            CheckMarineRoute28 = "OK"
    End Select
End Function

Private Function LoadMarineRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM MARINE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadMarineRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        LoadMarineRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadMarineRoute", Err.Number, Err.Description
    LoadMarineRoute = False
End Function

Public Function CheckMarineRoute68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckMarineRoute68 = "INVALID"
        Case cAmount > cLimit * 3
            CheckMarineRoute68 = "REFER"
        Case cAmount > cLimit
            CheckMarineRoute68 = "REVIEW"
        Case Else
            CheckMarineRoute68 = "OK"
    End Select
End Function

Public Function CheckMarineRoute1(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckMarineRoute1 = "INVALID"
        Case cAmount > cLimit * 5
            CheckMarineRoute1 = "REFER"
        Case cAmount > cLimit
            CheckMarineRoute1 = "REVIEW"
        Case Else
            CheckMarineRoute1 = "OK"
    End Select
End Function

Public Function CheckMarineRoute90(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckMarineRoute90 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineRoute90 = "REFER"
        Case cAmount > cLimit
            CheckMarineRoute90 = "REVIEW"
        Case Else
            CheckMarineRoute90 = "OK"
    End Select
End Function

Public Function CheckMarineRoute22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckMarineRoute22 = "INVALID"
        Case cAmount > cLimit * 2
            CheckMarineRoute22 = "REFER"
        Case cAmount > cLimit
            CheckMarineRoute22 = "REVIEW"
        Case Else
            CheckMarineRoute22 = "OK"
    End Select
End Function

