Attribute VB_Name = "modStorageReferral"
Option Explicit

' Module modStorageReferral - shared helpers for storage referral

Private Const MAX_STORAGE_REFERRAL As Long = 1000
Private m_ReferralNo As String
Private m_StorageRef As String
Private m_SurveyorRef As String
Private m_InsuredName As String
Private m_CreatedBy As String
Private m_CancelledFlag As String
Private m_DeductibleAmount As String
Private m_PortOfDischarge As String

Public Function FormatStorageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef = ""
        Exit Function
    End If
    FormatStorageRef = Trim$(CStr(v))
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckStorageReferral93(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckStorageReferral93 = "INVALID"
        Case cAmount > cLimit * 3
            CheckStorageReferral93 = "REFER"
        Case cAmount > cLimit
            CheckStorageReferral93 = "REVIEW"
        Case Else
            CheckStorageReferral93 = "OK"
    End Select
End Function

Public Function FormatNetAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatNetAmount = ""
        Exit Function
    End If
    FormatNetAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Private Function LoadStorageReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM STORAGE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadStorageReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_CancelledFlag = rs.Fields("CANCELLED_FLAG").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadStorageReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadStorageReferral", Err.Number, Err.Description
    LoadStorageReferral = False
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function CheckStorageReferral49(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckStorageReferral49 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageReferral49 = "REFER"
        Case cAmount > cLimit
            CheckStorageReferral49 = "REVIEW"
        Case Else
            CheckStorageReferral49 = "OK"
    End Select
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatStorageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStorageRef2 = ""
        Exit Function
    End If
    FormatStorageRef2 = Trim$(CStr(v))
End Function

Public Function CheckStorageReferral85(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckStorageReferral85 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageReferral85 = "REFER"
        Case cAmount > cLimit
            CheckStorageReferral85 = "REVIEW"
        Case Else
            CheckStorageReferral85 = "OK"
    End Select
End Function

