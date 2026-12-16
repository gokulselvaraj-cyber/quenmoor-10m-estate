Attribute VB_Name = "modApacCargoDepot"
Option Explicit

' Module modApacCargoDepot - shared helpers for apac cargo depot

Private Const MAX_APAC_CARGO_DEPOT As Long = 500
Private m_DepotNo As String
Private m_CargoRef As String
Private m_Quantity As String
Private m_EffectiveDate As String
Private m_VoyageRef As String
Private m_CargoClass As String
Private m_ApprovedFlag As String
Private m_ExpiryDate As String

Public Function FormatExpiryDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatExpiryDate = ""
        Exit Function
    End If
    FormatExpiryDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckApacCargoDepot52(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacCargoDepot52 = "INVALID"
        Case cAmount > cLimit * 3
            CheckApacCargoDepot52 = "REFER"
        Case cAmount > cLimit
            CheckApacCargoDepot52 = "REVIEW"
        Case Else
            CheckApacCargoDepot52 = "OK"
    End Select
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Public Function FormatContactEmail2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail2 = ""
        Exit Function
    End If
    FormatContactEmail2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef = ""
        Exit Function
    End If
    FormatSurveyorRef = Trim$(CStr(v))
End Function

Private Function LoadApacCargoDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadApacCargoDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoDepot", Err.Number, Err.Description
    LoadApacCargoDepot = False
End Function

Public Function FormatCreatedBy(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedBy = ""
        Exit Function
    End If
    FormatCreatedBy = Trim$(CStr(v))
End Function

Public Function FormatCargoRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef2 = ""
        Exit Function
    End If
    FormatCargoRef2 = Trim$(CStr(v))
End Function

Public Function FormatSurveyorRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSurveyorRef2 = ""
        Exit Function
    End If
    FormatSurveyorRef2 = Trim$(CStr(v))
End Function

Private Function LoadApacCargoDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadApacCargoDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoDepot2", Err.Number, Err.Description
    LoadApacCargoDepot2 = False
End Function

Private Function LoadApacCargoDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadApacCargoDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoDepot3", Err.Number, Err.Description
    LoadApacCargoDepot3 = False
End Function

Public Function FormatCargoRef3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef3 = ""
        Exit Function
    End If
    FormatCargoRef3 = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Private Function LoadApacCargoDepot4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_CARGO_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacCargoDepot4 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_ExpiryDate = rs.Fields("EXPIRY_DATE").Value & ""
        LoadApacCargoDepot4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacCargoDepot4", Err.Number, Err.Description
    LoadApacCargoDepot4 = False
End Function

