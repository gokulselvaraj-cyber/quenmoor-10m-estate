Attribute VB_Name = "modHullSurveyor"
Option Explicit

' Module modHullSurveyor - shared helpers for hull surveyor

Private Const MAX_HULL_SURVEYOR As Long = 5000
Private m_SurveyorNo As String
Private m_HullRef As String
Private m_Remarks As String
Private m_LienFlag As String
Private m_ContactEmail As String
Private m_PortOfDischarge As String
Private m_ExpiryDate As String
Private m_CreatedBy As String

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckHullSurveyor97(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullSurveyor97 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullSurveyor97 = "REFER"
        Case cAmount > cLimit
            CheckHullSurveyor97 = "REVIEW"
        Case Else
            CheckHullSurveyor97 = "OK"
    End Select
End Function

Public Function CheckHullSurveyor6(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckHullSurveyor6 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullSurveyor6 = "REFER"
        Case cAmount > cLimit
            CheckHullSurveyor6 = "REVIEW"
        Case Else
            CheckHullSurveyor6 = "OK"
    End Select
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Public Function FormatRemarks2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks2 = ""
        Exit Function
    End If
    FormatRemarks2 = Trim$(CStr(v))
End Function

Public Function FormatHullRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatHullRef = ""
        Exit Function
    End If
    FormatHullRef = Trim$(CStr(v))
End Function

Public Function CheckHullSurveyor44(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckHullSurveyor44 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullSurveyor44 = "REFER"
        Case cAmount > cLimit
            CheckHullSurveyor44 = "REVIEW"
        Case Else
            CheckHullSurveyor44 = "OK"
    End Select
End Function

Private Function LoadHullSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM HULL_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadHullSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_HullRef = rs.Fields("HULL_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        LoadHullSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadHullSurveyor", Err.Number, Err.Description
    LoadHullSurveyor = False
End Function

Public Function CheckHullSurveyor95(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckHullSurveyor95 = "INVALID"
        Case cAmount > cLimit * 3
            CheckHullSurveyor95 = "REFER"
        Case cAmount > cLimit
            CheckHullSurveyor95 = "REVIEW"
        Case Else
            CheckHullSurveyor95 = "OK"
    End Select
End Function

