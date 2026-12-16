Attribute VB_Name = "modAmerLiabilitySlip"
Option Explicit

' Module modAmerLiabilitySlip - shared helpers for amer liability slip

Private Const MAX_AMER_LIABILITY_SLIP As Long = 500
Private m_SlipNo As String
Private m_LiabilityRef As String
Private m_NetAmount As String
Private m_LienFlag As String
Private m_CargoClass As String
Private m_EffectiveDate As String
Private m_StatusCode As String
Private m_CreatedTs As String

Private Function LoadAmerLiabilitySlip(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilitySlip = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerLiabilitySlip = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilitySlip", Err.Number, Err.Description
    LoadAmerLiabilitySlip = False
End Function

Public Function FormatLiabilityRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef = ""
        Exit Function
    End If
    FormatLiabilityRef = Trim$(CStr(v))
End Function

Public Function FormatLiabilityRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLiabilityRef2 = ""
        Exit Function
    End If
    FormatLiabilityRef2 = Trim$(CStr(v))
End Function

Private Function LoadAmerLiabilitySlip2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilitySlip2 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerLiabilitySlip2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilitySlip2", Err.Number, Err.Description
    LoadAmerLiabilitySlip2 = False
End Function

Public Function CheckAmerLiabilitySlip36(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckAmerLiabilitySlip36 = "INVALID"
        Case cAmount > cLimit * 3
            CheckAmerLiabilitySlip36 = "REFER"
        Case cAmount > cLimit
            CheckAmerLiabilitySlip36 = "REVIEW"
        Case Else
            CheckAmerLiabilitySlip36 = "OK"
    End Select
End Function

Private Function LoadAmerLiabilitySlip3(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM AMER_LIABILITY_SLIP WHERE SLIP_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadAmerLiabilitySlip3 = False
    Else
        m_SlipNo = rs.Fields("SLIP_NO").Value & ""
        m_LiabilityRef = rs.Fields("LIABILITY_REF").Value & ""
        m_NetAmount = rs.Fields("NET_AMOUNT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_StatusCode = rs.Fields("STATUS_CODE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        LoadAmerLiabilitySlip3 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadAmerLiabilitySlip3", Err.Number, Err.Description
    LoadAmerLiabilitySlip3 = False
End Function

