# Apac1Project Deductible

Finance reconciles the apac1project deductible totals against the ledger at the end of each period.
The apac1project deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| country code | code | 2 |
| rate pct | dec | 7 |
| container count | int | 5 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Underwriting team.
