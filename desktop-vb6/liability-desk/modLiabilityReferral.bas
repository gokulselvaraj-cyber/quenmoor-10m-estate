Attribute VB_Name = "modLiabilityReferral"
Option Explicit

' Module modLiabilityReferral - shared helpers for liability referral

Private Const MAX_LIABILITY_REFERRAL As Long = 20000
Private m_ReferralNo As String
Private m_LiabilityRef As String
Private m_PerilCode As String
Private m_LienFlag As String
Private m_PortOfDischarge As String
Private m_SurveyorRef As String
Private m_LineCount As String
Private m_TreatyRef As String

Public Function CheckLiabilityReferral68(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral68 = "INVALID"
        Case cAmount > cLimit * 5
            CheckLiabilityReferral68 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral68 = "REVIEW"
        Case Else
            CheckLiabilityReferral68 = "OK"
    End Select
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function CheckLiabilityReferral55(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral55 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityReferral55 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral55 = "REVIEW"
        Case Else
            CheckLiabilityReferral55 = "OK"
    End Select
End Function

Public Function CheckLiabilityReferral21(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral21 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityReferral21 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral21 = "REVIEW"
        Case Else
            CheckLiabilityReferral21 = "OK"
    End Select
End Function

Private Function LoadLiabilityReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadLiabilityReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityReferral", Err.Number, Err.Description
    LoadLiabilityReferral = False
End Function

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function CheckLiabilityReferral52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral52 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityReferral52 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral52 = "REVIEW"
        Case Else
            CheckLiabilityReferral52 = "OK"
    End Select
End Function

Private Function LoadLiabilityReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadLiabilityReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityReferral2", Err.Number, Err.Description
    LoadLiabilityReferral2 = False
End Function

Public Function CheckLiabilityReferral64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral64 = "INVALID"
        Case cAmount > cLimit * 3
            CheckLiabilityReferral64 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral64 = "REVIEW"
        Case Else
            CheckLiabilityReferral64 = "OK"
    End Select
End Function

Public Function FormatTreatyRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTreatyRef = ""
        Exit Function
    End If
    FormatTreatyRef = Trim$(CStr(v))
End Function

Public Function CheckLiabilityReferral89(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral89 = "INVALID"
        Case cAmount > cLimit * 3
            CheckLiabilityReferral89 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral89 = "REVIEW"
        Case Else
            CheckLiabilityReferral89 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckLiabilityReferral98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral98 = "INVALID"
        Case cAmount > cLimit * 2
            CheckLiabilityReferral98 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral98 = "REVIEW"
        Case Else
            CheckLiabilityReferral98 = "OK"
    End Select
End Function

Public Function CheckLiabilityReferral85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckLiabilityReferral85 = "INVALID"
        Case cAmount > cLimit * 3
            CheckLiabilityReferral85 = "REFER"
        Case cAmount > cLimit
            CheckLiabilityReferral85 = "REVIEW"
        Case Else
            CheckLiabilityReferral85 = "OK"
    End Select
End Function

Public Function FormatQuantity(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatQuantity = ""
        Exit Function
    End If
    FormatQuantity = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Private Function LoadLiabilityReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM LIABILITY_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadLiabilityReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_TreatyRef = rs.Fields("TREATY_REF").Value & ""
        LoadLiabilityReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadLiabilityReferral3", Err.Number, Err.Description
    LoadLiabilityReferral3 = False
End Function

