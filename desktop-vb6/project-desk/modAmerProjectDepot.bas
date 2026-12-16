Attribute VB_Name = "modAmerProjectDepot"
Option Explicit

' Module modAmerProjectDepot - shared helpers for amer project depot

Private Const MAX_AMER_PROJECT_DEPOT As Long = 5000
Private m_DepotNo As String
Private m_ProjectRef As String
Private m_VoyageRef As String
Private m_PortOfLoading As String
Private m_SumInsured As String
Private m_PortOfDischarge As String
Private m_CurrencyCode As String
Private m_EffectiveDate As String

Private Function LoadAmerProjectDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerProjectDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectDepot", Err.Number, Err.Description
    LoadAmerProjectDepot = False
End Function

Public Function FormatProjectRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatProjectRef = ""
        Exit Function
    End If
    FormatProjectRef = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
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

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerProjectDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerProjectDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectDepot2", Err.Number, Err.Description
    LoadAmerProjectDepot2 = False
End Function

Private Function LoadAmerProjectDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerProjectDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectDepot3", Err.Number, Err.Description
    LoadAmerProjectDepot3 = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function CheckAmerProjectDepot42(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerProjectDepot42 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerProjectDepot42 = "REFER"
        Case cAmount > cLimit
            CheckAmerProjectDepot42 = "REVIEW"
        Case Else
            CheckAmerProjectDepot42 = "OK"
    End Select
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Private Function LoadAmerProjectDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_PROJECT_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerProjectDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerProjectDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerProjectDepot4", Err.Number, Err.Description
    LoadAmerProjectDepot4 = False
End Function

