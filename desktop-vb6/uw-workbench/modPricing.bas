Attribute VB_Name = "modPricing"
Option Explicit

' Module modPricing - shared helpers for project policy

Private Const MAX_PROJECT_POLICY As Long = 20000
Private m_PolicyNo As String
Private m_ProjectRef As String
Private m_EffectiveDate As String
Private m_InsuredName As String
Private m_PortOfLoading As String
Private m_Quantity As String
Private m_RatePct As String
Private m_LienFlag As String

Private Declare Function QnmPriceHullQuote Lib "qnmprice.dll" (ByVal sVesselClass As String, _
    ByVal cInsuredValue As Currency, ByVal lTermDays As Long, ByRef cPremium As Currency) As Long

Public Function QuoteHullPremium(ByVal sVesselClass As String, ByVal cValue As Currency, _
        ByVal lDays As Long) As Currency
    Dim cPremium As Currency
    Dim lRc As Long
    lRc = QnmPriceHullQuote(sVesselClass, cValue, lDays, cPremium)
    If lRc <> 0 Then
        Err.Raise vbObjectError + 513, "modPricing", "Pricing engine returned " & CStr(lRc)
    End If
    QuoteHullPremium = cPremium
End Function

Private Function LoadProjectPolicy(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectPolicy = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadProjectPolicy = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectPolicy", Err.Number, Err.Description
    LoadProjectPolicy = False
End Function

Public Function FormatVesselName(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVesselName = ""
        Exit Function
    End If
    FormatVesselName = Trim$(CStr(v))
End Function

Private Function LoadProjectPolicy2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM PROJECT_POLICY WHERE POLICY_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadProjectPolicy2 = False
    Else
        m_PolicyNo = rs.Fields("POLICY_NO").Value & ""
        m_ProjectRef = rs.Fields("PROJECT_REF").Value & ""
        m_EffectiveDate = rs.Fields("EFFECTIVE_DATE").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_PortOfLoading = rs.Fields("PORT_OF_LOADING").Value & ""
        m_Quantity = rs.Fields("QUANTITY").Value & ""
        m_RatePct = rs.Fields("RATE_PCT").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        LoadProjectPolicy2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadProjectPolicy2", Err.Number, Err.Description
    LoadProjectPolicy2 = False
End Function

