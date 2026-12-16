Attribute VB_Name = "modAmerStorageSurveyor"
Option Explicit

' Module modAmerStorageSurveyor - shared helpers for amer storage surveyor

Private Const MAX_AMER_STORAGE_SURVEYO As Long = 1000
Private m_SurveyorNo As String
Private m_StorageRef As String
Private m_LienFlag As String
Private m_ContactEmail As String
Private m_PortOfDischarge As String
Private m_TreatyRef As String
Private m_Quantity As String
Private m_CurrencyCode As String

Public Function CheckAmerStorageSurveyor37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageSurveyor37 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageSurveyor37 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageSurveyor37 = "REVIEW"
        Case Else
            CheckAmerStorageSurveyor37 = "OK"
    End Select
End Function

Public Function CheckAmerStorageSurveyor88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageSurveyor88 = "INVALID"
        Case cAmount > cLimit * 5
            CheckAmerStorageSurveyor88 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageSurveyor88 = "REVIEW"
        Case Else
            CheckAmerStorageSurveyor88 = "OK"
    End Select
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount = ""
        Exit Function
    End If
    FormatGrossAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadAmerStorageSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_STORAGE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerStorageSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_CurrencyCode = rs.Fields("CURRENCY_CODE").Value & ""
        LoadAmerStorageSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerStorageSurveyor", Err.Number, Err.Description
    LoadAmerStorageSurveyor = False
End Function

Public Function CheckAmerStorageSurveyor29(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageSurveyor29 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageSurveyor29 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageSurveyor29 = "REVIEW"
        Case Else
            CheckAmerStorageSurveyor29 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function CheckAmerStorageSurveyor28(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckAmerStorageSurveyor28 = "INVALID"
        Case cAmount > cLimit * 2
            CheckAmerStorageSurveyor28 = "REFER"
        Case cAmount > cLimit
            CheckAmerStorageSurveyor28 = "REVIEW"
        Case Else
            CheckAmerStorageSurveyor28 = "OK"
    End Select
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Public Function FormatGrossAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossAmount2 = ""
        Exit Function
    End If
    FormatGrossAmount2 = Format$(CCur(v), "#,##0.00")
End Function

