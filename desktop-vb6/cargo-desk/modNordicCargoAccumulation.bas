Attribute VB_Name = "modNordicCargoAccumulation"
Option Explicit

' Module modNordicCargoAccumulation - shared helpers for nordic cargo accumulation

Private Const MAX_NORDIC_CARGO_ACCUMUL As Long = 20000
Private m_AccumulationNo As String
Private m_CargoRef As String
Private m_InsuredName As String
Private m_LienFlag As String
Private m_SumInsured As String
Private m_CountryCode As String
Private m_DeductibleAmount As String
Private m_BrokerRef As String

Public Function FormatCreatedTs(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs = ""
        Exit Function
    End If
    FormatCreatedTs = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function CheckNordicCargoAccumulation37(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoAccumulation37 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoAccumulation37 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoAccumulation37 = "REVIEW"
        Case Else
            CheckNordicCargoAccumulation37 = "OK"
    End Select
End Function

Public Function CheckNordicCargoAccumulation22(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoAccumulation22 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicCargoAccumulation22 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoAccumulation22 = "REVIEW"
        Case Else
            CheckNordicCargoAccumulation22 = "OK"
    End Select
End Function

Public Function FormatCancelledFlag(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCancelledFlag = ""
        Exit Function
    End If
    FormatCancelledFlag = Trim$(CStr(v))
End Function

Public Function FormatContactEmail(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContactEmail = ""
        Exit Function
    End If
    FormatContactEmail = Trim$(CStr(v))
End Function

Private Function LoadNordicCargoAccumulation(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoAccumulation = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadNordicCargoAccumulation = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoAccumulation", Err.Number, Err.Description
    LoadNordicCargoAccumulation = False
End Function

Public Function CheckNordicCargoAccumulation65(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoAccumulation65 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoAccumulation65 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoAccumulation65 = "REVIEW"
        Case Else
            CheckNordicCargoAccumulation65 = "OK"
    End Select
End Function

Public Function FormatCreatedTs2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs2 = ""
        Exit Function
    End If
    FormatCreatedTs2 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Private Function LoadNordicCargoAccumulation2(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_CARGO_ACCUMULATION WHERE ACCUMULATION_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicCargoAccumulation2 = False
    Else
        m_AccumulationNo = rs.Fields("ACCUMULATION_NO").Value & ""
        m_CargoRef = rs.Fields("CARGO_REF").Value & ""
        m_InsuredName = rs.Fields("INSURED_NAME").Value & ""
        m_LienFlag = rs.Fields("LIEN_FLAG").Value & ""
        m_SumInsured = rs.Fields("SUM_INSURED").Value & ""
        m_CountryCode = rs.Fields("COUNTRY_CODE").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_BrokerRef = rs.Fields("BROKER_REF").Value & ""
        LoadNordicCargoAccumulation2 = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicCargoAccumulation2", Err.Number, Err.Description
    LoadNordicCargoAccumulation2 = False
End Function

Public Function CheckNordicCargoAccumulation92(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoAccumulation92 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoAccumulation92 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoAccumulation92 = "REVIEW"
        Case Else
            CheckNordicCargoAccumulation92 = "OK"
    End Select
End Function

Public Function FormatVoyageRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef = ""
        Exit Function
    End If
    FormatVoyageRef = Trim$(CStr(v))
End Function

Public Function FormatCargoRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoRef = ""
        Exit Function
    End If
    FormatCargoRef = Trim$(CStr(v))
End Function

Public Function FormatCreatedTs3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCreatedTs3 = ""
        Exit Function
    End If
    FormatCreatedTs3 = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatVoyageRef2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatVoyageRef2 = ""
        Exit Function
    End If
    FormatVoyageRef2 = Trim$(CStr(v))
End Function

Public Function CheckNordicCargoAccumulation83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 25000
    Select Case True
        Case cAmount <= 0
            CheckNordicCargoAccumulation83 = "INVALID"
        Case cAmount > cLimit * 3
            CheckNordicCargoAccumulation83 = "REFER"
        Case cAmount > cLimit
            CheckNordicCargoAccumulation83 = "REVIEW"
        Case Else
            CheckNordicCargoAccumulation83 = "OK"
    End Select
End Function

