Attribute VB_Name = "modNordicInlandSlip"
Option Explicit

' Module modNordicInlandSlip - shared helpers for nordic inland slip

Private Const MAX_NORDIC_INLAND_SLIP As Long = 20000
Private m_SlipNo As String
Private m_InlandRef As String
Private m_VoyageRef As String
Private m_CountryCode As String
Private m_LineCount As String
Private m_InsuredName As String
Private m_CreatedBy As String
Private m_UpdatedTs As String

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicInlandSlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandSlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandSlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandSlip", Err.Number, Err.Description
    LoadNordicInlandSlip = False
End Function

Private Function LoadNordicInlandSlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandSlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandSlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandSlip2", Err.Number, Err.Description
    LoadNordicInlandSlip2 = False
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatDeductibleAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount2 = ""
        Exit Function
    End If
    FormatDeductibleAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Private Function LoadNordicInlandSlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_INLAND_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicInlandSlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_InlandRef = rs.Fields("INLAND_REF").Value & ""
        m_VoyageRef = rs.Fields("VOYAGE_REF").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_CreatedBy = rs.Fields("CREATED_BY").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadNordicInlandSlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicInlandSlip3", Err.Number, Err.Description
    LoadNordicInlandSlip3 = False
End Function

