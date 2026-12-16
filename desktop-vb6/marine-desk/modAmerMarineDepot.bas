Attribute VB_Name = "modAmerMarineDepot"
Option Explicit

' Module modAmerMarineDepot - shared helpers for amer marine depot

Private Const MAX_AMER_MARINE_DEPOT As Long = 5000
Private m_DepotNo As String
Private m_MarineRef As String
Private m_EffectiveDate As String
Private m_TaxAmount As String
Private m_Quantity As String
Private m_ContactEmail As String
Private m_VoyageRef As String
Private m_CancelledFlag As String

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function FormatMarineRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatMarineRef = ""
        Exit Function
    End If
    FormatMarineRef = Trim$(CStr(v))
End Function

Public Function CheckAmerMarineDepot70(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot70 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineDepot70 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot70 = "REVIEW"
        Case Else
            CheckAmerMarineDepot70 = "OK"
    End Select
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function CheckAmerMarineDepot22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot22 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineDepot22 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot22 = "REVIEW"
        Case Else
            CheckAmerMarineDepot22 = "OK"
    End Select
End Function

Public Function CheckAmerMarineDepot20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot20 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineDepot20 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot20 = "REVIEW"
        Case Else
            CheckAmerMarineDepot20 = "OK"
    End Select
End Function

Public Function FormatContainerCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount2 = ""
        Exit Function
    End If
    FormatContainerCount2 = Trim$(CStr(v))
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function CheckAmerMarineDepot97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot97 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineDepot97 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot97 = "REVIEW"
        Case Else
            CheckAmerMarineDepot97 = "OK"
    End Select
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerMarineDepot77(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot77 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerMarineDepot77 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot77 = "REVIEW"
        Case Else
            CheckAmerMarineDepot77 = "OK"
    End Select
End Function

Public Function CheckAmerMarineDepot30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot30 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerMarineDepot30 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot30 = "REVIEW"
        Case Else
            CheckAmerMarineDepot30 = "OK"
    End Select
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckAmerMarineDepot57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerMarineDepot57 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerMarineDepot57 = "REFER"
        Case cAmount > cLimit
            CheckAmerMarineDepot57 = "REVIEW"
        Case Else
            CheckAmerMarineDepot57 = "OK"
    End Select
End Function

Private Function LoadAmerMarineDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerMarineDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineDepot", Err.Number, Err.Description
    LoadAmerMarineDepot = False
End Function

Private Function LoadAmerMarineDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_MARINE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerMarineDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_MarineRef = rs.Fields("MARINE_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        LoadAmerMarineDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerMarineDepot2", Err.Number, Err.Description
    LoadAmerMarineDepot2 = False
End Function

