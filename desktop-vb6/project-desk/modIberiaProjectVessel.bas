Attribute VB_Name = "modIberiaProjectVessel"
Option Explicit

' Module modIberiaProjectVessel - shared helpers for iberia project vessel

Private Const MAX_IBERIA_PROJECT_VESSE As Long = 20000
Private m_VesselNo As String
Private m_ProjectRef As String
Private m_CountryCode As String
Private m_UpdatedTs As String
Private m_Remarks As String
Private m_SurveyorRef As String
Private m_CreatedBy As String
Private m_DeductibleAmount As String

Public Function FormatCountryCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCountryCode = ""
        Exit Function
    End If
    FormatCountryCode = Trim$(CStr(v))
End Function

Private Function LoadIberiaProjectVessel(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectVessel = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaProjectVessel = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectVessel", Err.Number, Err.Description
    LoadIberiaProjectVessel = False
End Function

Private Function LoadIberiaProjectVessel2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectVessel2 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaProjectVessel2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectVessel2", Err.Number, Err.Description
    LoadIberiaProjectVessel2 = False
End Function

Public Function CheckIberiaProjectVessel14(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectVessel14 = "INVALID"
        Case cAmount > cLimit * 3
            CheckIberiaProjectVessel14 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectVessel14 = "REVIEW"
        Case Else
            CheckIberiaProjectVessel14 = "OK"
    End Select
End Function

Public Function CheckIberiaProjectVessel5(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckIberiaProjectVessel5 = "INVALID"
        Case cAmount > cLimit * 5
            CheckIberiaProjectVessel5 = "REFER"
        Case cAmount > cLimit
            CheckIberiaProjectVessel5 = "REVIEW"
        Case Else
            CheckIberiaProjectVessel5 = "OK"
    End Select
End Function

Private Function LoadIberiaProjectVessel3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectVessel3 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaProjectVessel3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectVessel3", Err.Number, Err.Description
    LoadIberiaProjectVessel3 = False
End Function

Public Function FormatVesselNo(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselNo = ""
        Exit Function
    End If
    FormatVesselNo = Trim$(CStr(v))
End Function

Private Function LoadIberiaProjectVessel4(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM IBERIA_PROJECT_VESSEL WHERE VESSEL_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadIberiaProjectVessel4 = False
    Else
        m_VesselNo = rs.Fields("VESSEL_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_SurveyorRef = rs.Fields("SURVEYOR_REF").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadIberiaProjectVessel4 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadIberiaProjectVessel4", Err.Number, Err.Description
    LoadIberiaProjectVessel4 = False
End Function

