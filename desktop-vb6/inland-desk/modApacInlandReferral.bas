Attribute VB_Name = "modApacInlandReferral"
Option Explicit

' Module modApacInlandReferral - shared helpers for apac inland referral

Private Const MAX_APAC_INLAND_REFERRAL As Long = 1000
Private m_ReferralNo As String
Private m_InlandRef As String
Private m_ApprovedFlag As String
Private m_CreatedTs As String
Private m_PortOfDischarge As String
Private m_VoyageRef As String
Private m_GrossWeightKg As String
Private m_TaxAmount As String

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatGrossWeightKg(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatGrossWeightKg = ""
        Exit Function
    End If
    FormatGrossWeightKg = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckApacInlandReferral23(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandReferral23 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandReferral23 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandReferral23 = "REVIEW"
        Case Else
            CheckApacInlandReferral23 = "OK"
    End Select
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadApacInlandReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadApacInlandReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandReferral", Err.Number, Err.Description
    LoadApacInlandReferral = False
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckApacInlandReferral87(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandReferral87 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacInlandReferral87 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandReferral87 = "REVIEW"
        Case Else
            CheckApacInlandReferral87 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacInlandReferral73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandReferral73 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacInlandReferral73 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandReferral73 = "REVIEW"
        Case Else
            CheckApacInlandReferral73 = "OK"
    End Select
End Function

Public Function CheckApacInlandReferral11(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandReferral11 = "INVALID"
        Case cAmount > cLimit * 5
            CheckApacInlandReferral11 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandReferral11 = "REVIEW"
        Case Else
            CheckApacInlandReferral11 = "OK"
    End Select
End Function

Private Function LoadApacInlandReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadApacInlandReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandReferral2", Err.Number, Err.Description
    LoadApacInlandReferral2 = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function CheckApacInlandReferral88(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandReferral88 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandReferral88 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandReferral88 = "REVIEW"
        Case Else
            CheckApacInlandReferral88 = "OK"
    End Select
End Function

Public Function CheckApacInlandReferral57(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckApacInlandReferral57 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacInlandReferral57 = "REFER"
        Case cAmount > cLimit
            CheckApacInlandReferral57 = "REVIEW"
        Case Else
            CheckApacInlandReferral57 = "OK"
    End Select
End Function

Private Function LoadApacInlandReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_INLAND_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacInlandReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        LoadApacInlandReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacInlandReferral3", Err.Number, Err.Description
    LoadApacInlandReferral3 = False
End Function

