# Apac Project Instalment

Finance reconciles the apac project instalment totals against the ledger at the end of each period.
The apac project instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |

Owner: Underwriting team.
