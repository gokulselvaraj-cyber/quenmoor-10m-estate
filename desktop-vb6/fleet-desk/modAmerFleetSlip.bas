Attribute VB_Name = "modAmerFleetSlip"
Option Explicit

' Module modAmerFleetSlip - shared helpers for amer fleet slip

Private Const MAX_AMER_FLEET_SLIP As Long = 5000
Private m_SlipNo As String
Private m_FleetRef As String
Private m_CreatedBy As String
Private m_TaxAmount As String
Private m_SumInsured As String
Private m_Remarks As String
Private m_ContactEmail As String
Private m_EffectiveDate As String

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount3 = ""
        Exit Function
    End If
    FormatTaxAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerFleetSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerFleetSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetSlip", Err.Number, Err.Description
    LoadAmerFleetSlip = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerFleetSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_FLEET_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerFleetSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        LoadAmerFleetSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerFleetSlip2", Err.Number, Err.Description
    LoadAmerFleetSlip2 = False
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function CheckAmerFleetSlip43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetSlip43 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerFleetSlip43 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetSlip43 = "REVIEW"
        Case Else
            CheckAmerFleetSlip43 = "OK"
    End Select
End Function

Public Function CheckAmerFleetSlip30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetSlip30 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerFleetSlip30 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetSlip30 = "REVIEW"
        Case Else
            CheckAmerFleetSlip30 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckAmerFleetSlip80(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetSlip80 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerFleetSlip80 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetSlip80 = "REVIEW"
        Case Else
            CheckAmerFleetSlip80 = "OK"
    End Select
End Function

Public Function FormatTaxAmount4(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount4 = ""
        Exit Function
    End If
    FormatTaxAmount4 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerFleetSlip98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerFleetSlip98 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerFleetSlip98 = "REFER"
        Case cAmount > cLimit
            CheckAmerFleetSlip98 = "REVIEW"
        Case Else
            CheckAmerFleetSlip98 = "OK"
    End Select
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

