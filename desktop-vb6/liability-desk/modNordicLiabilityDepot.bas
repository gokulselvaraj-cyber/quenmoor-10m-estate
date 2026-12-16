Attribute VB_Name = "modNordicLiabilityDepot"
Option Explicit

' Module modNordicLiabilityDepot - shared helpers for nordic liability depot

Private Const MAX_NORDIC_LIABILITY_DEP As Long = 20000
Private m_DepotNo As String
Private m_LiabilityRef As String
Private m_PerilCode As String
Private m_PortOfDischarge As String
Private m_LienFlag As String
Private m_EffectiveDate As String
Private m_LineCount As String
Private m_SumInsured As String

Public Function FormatUpdatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatUpdatedTs = ""
        Exit Function
    End If
    FormatUpdatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicLiabilityDepot31(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicLiabilityDepot31 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicLiabilityDepot31 = "REFER"
        Case cAmount > cLimit
            CheckNordicLiabilityDepot31 = "REVIEW"
        Case Else
            CheckNordicLiabilityDepot31 = "OK"
    End Select
End Function

Public Function FormatSumInsured(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured = ""
        Exit Function
    End If
    FormatSumInsured = Format$(CCur(v), "#,##0.00")
End Function

Private Function LoadNordicLiabilityDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicLiabilityDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityDepot", Err.Number, Err.Description
    LoadNordicLiabilityDepot = False
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Private Function LoadNordicLiabilityDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicLiabilityDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_PerilCode = rs.Fields("PERIL_CODE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_LineCount = rs.Fields("LINE_COUNT").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        LoadNordicLiabilityDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicLiabilityDepot2", Err.Number, Err.Description
    LoadNordicLiabilityDepot2 = False
End Function

Public Function FormatSumInsured2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSumInsured2 = ""
        Exit Function
    End If
    FormatSumInsured2 = Format$(CCur(v), "#,##0.00")
End Function

