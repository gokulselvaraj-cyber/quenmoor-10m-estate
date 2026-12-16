Attribute VB_Name = "modNordicLiabilitySlip"
Option Explicit

' Module modNordicLiabilitySlip - shared helpers for nordic liability slip

Private Const MAX_NORDIC_LIABILITY_SLI As Long = 1000
Private m_SlipNo As String
Private m_LiabilityRef As String
Private m_Priority As String
Private m_ApprovedFlag As String
Private m_InsuredName As String
Private m_GrossWeightKg As String
Private m_ContainerCount As String
Private m_CountryCode As String

Private Function LoadNordicLiabilitySlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilitySlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicLiabilitySlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilitySlip", Err.Number, Err.Description
    LoadNordicLiabilitySlip = False
End Function

Public Function FormatInsuredName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName = ""
        Exit Function
    End If
    FormatInsuredName = Trim$(CStr(v))
End Function

Public Function CheckNordicLiabilitySlip98(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilitySlip98 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicLiabilitySlip98 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilitySlip98 = "REVIEW"
        Case Else
            CheckNordicLiabilitySlip98 = "OK"
    End Select
End Function

Public Function FormatInsuredName2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatInsuredName2 = ""
        Exit Function
    End If
    FormatInsuredName2 = Trim$(CStr(v))
End Function

Private Function LoadNordicLiabilitySlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilitySlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_Priority = rs.Fields("PRIORITY").Value & ""
        m_ApprovedFlag = rs.Fields("APPROVED_FLAG").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_GrossWeightKg = rs.Fields("GROSS_WEIGHT_KG").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        LoadNordicLiabilitySlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilitySlip2", Err.Number, Err.Description
    LoadNordicLiabilitySlip2 = False
End Function

