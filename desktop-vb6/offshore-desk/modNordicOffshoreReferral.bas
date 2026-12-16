Attribute VB_Name = "modNordicOffshoreReferral"
Option Explicit

' Module modNordicOffshoreReferral - shared helpers for nordic offshore referral

Private Const MAX_NORDIC_OFFSHORE_REFE As Long = 5000
Private m_ReferralNo As String
Private m_OffshoreRef As String
Private m_SumInsured As String
Private m_ExpiryDate As String
Private m_CreatedBy As String
Private m_VoyageRef As String
Private m_Remarks As String
Private m_ApprovedFlag As String

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Private Function LoadNordicOffshoreReferral(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreReferral = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicOffshoreReferral = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreReferral", Err.Number, Err.Description
    LoadNordicOffshoreReferral = False
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

Public Function CheckNordicOffshoreReferral38(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreReferral38 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreReferral38 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreReferral38 = "REVIEW"
        Case Else
            CheckNordicOffshoreReferral38 = "OK"
    End Select
End Function

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicOffshoreReferral73(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreReferral73 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicOffshoreReferral73 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreReferral73 = "REVIEW"
        Case Else
            CheckNordicOffshoreReferral73 = "OK"
    End Select
End Function

Public Function FormatReferralNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatReferralNo = ""
        Exit Function
    End If
    FormatReferralNo = Trim$(CStr(v))
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Private Function LoadNordicOffshoreReferral2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreReferral2 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicOffshoreReferral2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreReferral2", Err.Number, Err.Description
    LoadNordicOffshoreReferral2 = False
End Function

Private Function LoadNordicOffshoreReferral3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreReferral3 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicOffshoreReferral3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreReferral3", Err.Number, Err.Description
    LoadNordicOffshoreReferral3 = False
End Function

Public Function CheckNordicOffshoreReferral56(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicOffshoreReferral56 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicOffshoreReferral56 = "REFER"
        Case cAmount > cLimit
            CheckNordicOffshoreReferral56 = "REVIEW"
        Case Else
            CheckNordicOffshoreReferral56 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicOffshoreReferral4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreReferral4 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicOffshoreReferral4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreReferral4", Err.Number, Err.Description
    LoadNordicOffshoreReferral4 = False
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicOffshoreReferral5(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_OFFSHORE_REFERRAL WHERE REFERRAL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicOffshoreReferral5 = False
    Else
        m_ReferralNo = rs.Fields("REFERRAL_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        LoadNordicOffshoreReferral5 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicOffshoreReferral5", Err.Number, Err.Description
    LoadNordicOffshoreReferral5 = False
End Function

