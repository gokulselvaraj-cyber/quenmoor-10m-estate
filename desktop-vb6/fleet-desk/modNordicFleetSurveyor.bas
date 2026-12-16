Attribute VB_Name = "modNordicFleetSurveyor"
Option Explicit

' Module modNordicFleetSurveyor - shared helpers for nordic fleet surveyor

Private Const MAX_NORDIC_FLEET_SURVEYO As Long = 500
Private m_SurveyorNo As String
Private m_FleetRef As String
Private m_DeductibleAmount As String
Private m_SettlementDate As String
Private m_CreatedTs As String
Private m_ContainerCount As String
Private m_CargoClass As String
Private m_PortOfDischarge As String

Public Function FormatLineCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount = ""
        Exit Function
    End If
    FormatLineCount = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount = ""
        Exit Function
    End If
    FormatTaxAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatSettlementDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatSettlementDate = ""
        Exit Function
    End If
    FormatSettlementDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatPortOfDischarge(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfDischarge = ""
        Exit Function
    End If
    FormatPortOfDischarge = Trim$(CStr(v))
End Function

Public Function FormatCargoClass(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass = ""
        Exit Function
    End If
    FormatCargoClass = Trim$(CStr(v))
End Function

Public Function FormatCargoClass2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass2 = ""
        Exit Function
    End If
    FormatCargoClass2 = Trim$(CStr(v))
End Function

Public Function FormatLineCount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount2 = ""
        Exit Function
    End If
    FormatLineCount2 = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetSurveyor74(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 100000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetSurveyor74 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicFleetSurveyor74 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetSurveyor74 = "REVIEW"
        Case Else
            CheckNordicFleetSurveyor74 = "OK"
    End Select
End Function

Public Function FormatTaxAmount2(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount2 = ""
        Exit Function
    End If
    FormatTaxAmount2 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatPortOfLoading(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPortOfLoading = ""
        Exit Function
    End If
    FormatPortOfLoading = Trim$(CStr(v))
End Function

Public Function FormatCargoClass3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatCargoClass3 = ""
        Exit Function
    End If
    FormatCargoClass3 = Trim$(CStr(v))
End Function

Public Function FormatLineCount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatLineCount3 = ""
        Exit Function
    End If
    FormatLineCount3 = Trim$(CStr(v))
End Function

Public Function FormatTaxAmount3(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatTaxAmount3 = ""
        Exit Function
    End If
    FormatTaxAmount3 = Format$(CCur(v), "#,##0.00")
End Function

Public Function FormatEffectiveDate(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatEffectiveDate = ""
        Exit Function
    End If
    FormatEffectiveDate = Format$(CDate(v), "dd-mmm-yyyy")
End Function

Public Function FormatContainerCount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatContainerCount = ""
        Exit Function
    End If
    FormatContainerCount = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetSurveyor83(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 5000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetSurveyor83 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicFleetSurveyor83 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetSurveyor83 = "REVIEW"
        Case Else
            CheckNordicFleetSurveyor83 = "OK"
    End Select
End Function

Public Function FormatDeductibleAmount(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatDeductibleAmount = ""
        Exit Function
    End If
    FormatDeductibleAmount = Format$(CCur(v), "#,##0.00")
End Function

Public Function CheckNordicFleetSurveyor64(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 2500000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetSurveyor64 = "INVALID"
        Case cAmount > cLimit * 2
            CheckNordicFleetSurveyor64 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetSurveyor64 = "REVIEW"
        Case Else
            CheckNordicFleetSurveyor64 = "OK"
    End Select
End Function

Public Function FormatPriority(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatPriority = ""
        Exit Function
    End If
    FormatPriority = Trim$(CStr(v))
End Function

Public Function FormatFleetRef(ByVal v As Variant) As String
    If IsNull(v) Or IsEmpty(v) Then
        FormatFleetRef = ""
        Exit Function
    End If
    FormatFleetRef = Trim$(CStr(v))
End Function

Public Function CheckNordicFleetSurveyor47(ByVal cAmount As Currency) As String
    Dim cLimit As Currency
    cLimit = 500000
    Select Case True
        Case cAmount <= 0
            CheckNordicFleetSurveyor47 = "INVALID"
        Case cAmount > cLimit * 5
            CheckNordicFleetSurveyor47 = "REFER"
        Case cAmount > cLimit
            CheckNordicFleetSurveyor47 = "REVIEW"
        Case Else
            CheckNordicFleetSurveyor47 = "OK"
    End Select
End Function

Private Function LoadNordicFleetSurveyor(ByVal sKey As String) As Boolean
    Dim cn As ADODB.Connection
    Dim rs As ADODB.Recordset
    On Error GoTo ErrHandler
    Set cn = modDatabase.OpenConnection()
    Set rs = New ADODB.Recordset
    rs.Open "SELECT * FROM NORDIC_FLEET_SURVEYOR WHERE SURVEYOR_NO = '" & Replace(sKey, "'", "''") & "'", cn, adOpenStatic, adLockReadOnly
    If rs.EOF Then
        LoadNordicFleetSurveyor = False
    Else
        m_SurveyorNo = rs.Fields("SURVEYOR_NO").Value & ""
        m_FleetRef = rs.Fields("FLEET_REF").Value & ""
        m_DeductibleAmount = rs.Fields("DEDUCTIBLE_AMOUNT").Value & ""
        m_SettlementDate = rs.Fields("SETTLEMENT_DATE").Value & ""
        m_CreatedTs = rs.Fields("CREATED_TS").Value & ""
        m_ContainerCount = rs.Fields("CONTAINER_COUNT").Value & ""
        m_CargoClass = rs.Fields("CARGO_CLASS").Value & ""
        m_PortOfDischarge = rs.Fields("PORT_OF_DISCHARGE").Value & ""
        LoadNordicFleetSurveyor = True
    End If
    rs.Close
    Set rs = Nothing
    cn.Close
    Exit Function
ErrHandler:
    LogError "LoadNordicFleetSurveyor", Err.Number, Err.Description
    LoadNordicFleetSurveyor = False
End Function

