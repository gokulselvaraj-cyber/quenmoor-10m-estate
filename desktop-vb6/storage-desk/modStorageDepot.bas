Attribute VB_Name = "modStorageDepot"
Option Explicit

' Module modStorageDepot - shared helpers for storage depot

Private Const MAX_STORAGE_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_StorageRef As String
Private m_SurveyorRef As String
Private m_ApprovedFlag As String
Private m_VoyageRef As String
Private m_RatePct As String
Private m_TaxAmount As String
Private m_StatusCode As String

Public Function CheckStorageDepot36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckStorageDepot36 = "INVALID"
        Case cAmount > cLimit * 5
            CheckStorageDepot36 = "REFER"
        Case cAmount > cLimit
            CheckStorageDepot36 = "REVIEW"
        Case Else
            CheckStorageDepot36 = "OK"
    End Select
End Function

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckStorageDepot43(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckStorageDepot43 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageDepot43 = "REFER"
        Case cAmount > cLimit
            CheckStorageDepot43 = "REVIEW"
        Case Else
            CheckStorageDepot43 = "OK"
    End Select
End Function

Public Function FormatApprovedFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag = ""
        Exit Function
    End If
    FormatApprovedFlag = Trim$(CStr(v))
End Function

Public Function CheckStorageDepot75(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckStorageDepot75 = "INVALID"
        Case cAmount > cLimit * 3
            CheckStorageDepot75 = "REFER"
        Case cAmount > cLimit
            CheckStorageDepot75 = "REVIEW"
        Case Else
            CheckStorageDepot75 = "OK"
    End Select
End Function

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadStorageDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM STORAGE_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadStorageDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_StorageRef = rs.Fields("STORAGE_REF").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        LoadStorageDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadStorageDepot", Err.Number, Err.Description
    LoadStorageDepot = False
End Function

Public Function FormatRatePct(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRatePct = ""
        Exit Function
    End If
    FormatRatePct = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function FormatStatusCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatStatusCode = ""
        Exit Function
    End If
    FormatStatusCode = Trim$(CStr(v))
End Function

Public Function CheckStorageDepot30(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckStorageDepot30 = "INVALID"
        Case cAmount > cLimit * 2
            CheckStorageDepot30 = "REFER"
        Case cAmount > cLimit
            CheckStorageDepot30 = "REVIEW"
        Case Else
            CheckStorageDepot30 = "OK"
    End Select
End Function

Public Function CheckStorageDepot64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckStorageDepot64 = "INVALID"
        Case cAmount > cLimit * 5
            CheckStorageDepot64 = "REFER"
        Case cAmount > cLimit
            CheckStorageDepot64 = "REVIEW"
        Case Else
            CheckStorageDepot64 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatApprovedFlag2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatApprovedFlag2 = ""
        Exit Function
    End If
    FormatApprovedFlag2 = Trim$(CStr(v))
End Function

