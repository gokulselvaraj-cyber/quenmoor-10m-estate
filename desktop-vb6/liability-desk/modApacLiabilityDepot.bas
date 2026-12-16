Attribute VB_Name = "modApacLiabilityDepot"
Option Explicit

' Module modApacLiabilityDepot - shared helpers for apac liability depot

Private Const MAX_APAC_LIABILITY_DEPOT As Long = 1000
Private m_DepotNo As String
Private m_LiabilityRef As String
Private m_LienFlag As String
Private m_TaxAmount As String
Private m_EffectiveDate As String
Private m_PortOfDischarge As String
Private m_DeductibleAmount As String
Private m_UpdatedTs As String

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Private Function LoadApacLiabilityDepot(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityDepot = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadApacLiabilityDepot = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityDepot", Err.Number, Err.Description
    LoadApacLiabilityDepot = False
End Function

Private Function LoadApacLiabilityDepot2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityDepot2 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadApacLiabilityDepot2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityDepot2", Err.Number, Err.Description
    LoadApacLiabilityDepot2 = False
End Function

Private Function LoadApacLiabilityDepot3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM APAC_LIABILITY_DEPOT WHERE DEPOT_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadApacLiabilityDepot3 = False
    Else
        m_DepotNo = rs.Fields("DEPOT_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_TaxAmount = rs.Fields("TAX_AMOUNT").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_UpdatedTs = rs.Fields("UPDATED_TS").Value & ""
        LoadApacLiabilityDepot3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadApacLiabilityDepot3", Err.Number, Err.Description
    LoadApacLiabilityDepot3 = False
End Function

