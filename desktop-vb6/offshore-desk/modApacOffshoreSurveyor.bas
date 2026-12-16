Attribute VB_Name = "modApacOffshoreSurveyor"
Option Explicit

' Module modApacOffshoreSurveyor - shared helpers for apac offshore surveyor

Private Const MAX_APAC_OFFSHORE_SURVEY As Long = 500
Private m_SurveyorNo As String
Private m_OffshoreRef As String
Private m_Priority As String
Private m_LienFlag As String
Private m_Remarks As String
Private m_VesselName As String
Private m_Quantity As String
Private m_DeductibleAmount As String

Private Function LoadApacOffshoreSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacOffshoreSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreSurveyor", Err.Number, Err.Description
    LoadApacOffshoreSurveyor = False
End Function

Private Function LoadApacOffshoreSurveyor2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreSurveyor2 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacOffshoreSurveyor2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreSurveyor2", Err.Number, Err.Description
    LoadApacOffshoreSurveyor2 = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Public Function CheckApacOffshoreSurveyor20(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckApacOffshoreSurveyor20 = "INVALID"
        Case cAmount > cLimit * 2
            CheckApacOffshoreSurveyor20 = "REFER"
        Case cAmount > cLimit
            CheckApacOffshoreSurveyor20 = "REVIEW"
        Case Else
            CheckApacOffshoreSurveyor20 = "OK"
    End Select
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Private Function LoadApacOffshoreSurveyor3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_OFFSHORE_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacOffshoreSurveyor3 = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_OffshoreRef = rs.Fields("OFFSHORE_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        LoadApacOffshoreSurveyor3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacOffshoreSurveyor3", Err.Number, Err.Description
    LoadApacOffshoreSurveyor3 = False
End Function

Public Function FormatPerilCode(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPerilCode = ""
        Exit Function
    End If
    FormatPerilCode = Trim$(CStr(v))
End Function

