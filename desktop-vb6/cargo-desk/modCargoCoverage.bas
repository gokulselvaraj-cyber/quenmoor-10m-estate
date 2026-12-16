Attribute VB_Name = "modCargoCoverage"
Option Explicit

' Module modCargoCoverage - shared helpers for cargo coverage

Private Const MAX_CARGO_COVERAGE As Long = 1000
Private m_CoverageNo As String
Private m_CargoRef As String
Private m_ContactEmail As String
Private m_VesselName As String
Private m_ContainerCount As String
Private m_LienFlag As String
Private m_InsuredName As String
Private m_Remarks As String

Private Function LoadCargoCoverage(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoCoverage = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadCargoCoverage = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoCoverage", Err.Number, Err.Description
    LoadCargoCoverage = False
End Function

Public Function CheckCargoCoverage33(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckCargoCoverage33 = "INVALID"
        Case cAmount > cLimit * 5
            CheckCargoCoverage33 = "REFER"
        Case cAmount > cLimit
            CheckCargoCoverage33 = "REVIEW"
        Case Else
            CheckCargoCoverage33 = "OK"
    End Select
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Private Function LoadCargoCoverage2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM CARGO_COVERAGE WHERE COVERAGE_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadCargoCoverage2 = False
    Else
        m_CoverageNo = rs.Fields("COVERAGE_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_ContactEmail = rs.Fields("CONTACT_EMAIL").Value & ""
        m_VesselName = rs.Fields("VESSEL_NAME").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_Remarks = rs.Fields("REMARKS").Value & ""
        LoadCargoCoverage2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadCargoCoverage2", Err.Number, Err.Description
    LoadCargoCoverage2 = False
End Function

Public Function FormatRemarks(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatRemarks = ""
        Exit Function
    End If
    FormatRemarks = Trim$(CStr(v))
End Function

