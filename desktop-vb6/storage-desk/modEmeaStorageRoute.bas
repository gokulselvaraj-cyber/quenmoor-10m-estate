Attribute VB_Name = "modEmeaStorageRoute"
Option Explicit

' Module modEmeaStorageRoute - shared helpers for emea storage route

Private Const MAX_EMEA_STORAGE_ROUTE As Long = 500
Private m_RouteNo As String
Private m_StorageRef As String
Private m_GrossWeightKg As String
Private m_GrossAmount As String
Private m_DeductibleAmount As String
Private m_PortOfLoading As String
Private m_TreatyRef As String
Private m_ReserveAmount As String

Public Function FormatRouteNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRouteNo = ""
        Exit Function
    End If
    FormatRouteNo = Trim$(CStr(v))
End Function

Private Function LoadEmeaStorageRoute(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRoute = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaStorageRoute = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRoute", Err.Number, Err.Description
    LoadEmeaStorageRoute = False
End Function

Private Function LoadEmeaStorageRoute2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM EMEA_STORAGE_ROUTE WHERE ROUTE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadEmeaStorageRoute2 = False
    Else
        m_RouteNo = rs.Fields("ROUTE_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_GrossAmount = rs.Fields("GROSS_AMOUNT").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_ReserveAmount = rs.Fields("RESERVE_AMOUNT").Value & ""
        LoadEmeaStorageRoute2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadEmeaStorageRoute2", Err.Number, Err.Description
    LoadEmeaStorageRoute2 = False
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckEmeaStorageRoute64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckEmeaStorageRoute64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckEmeaStorageRoute64 = "REFER"
        Case cAmount > cLimit
            CheckEmeaStorageRoute64 = "REVIEW"
        Case Else
            CheckEmeaStorageRoute64 = "OK"
    End Select
End Function

