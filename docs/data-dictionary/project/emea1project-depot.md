# Emea1Project Depot

The emea1project depot is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1project depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| project ref | str | 10 |
| broker ref | str | 14 |
| currency code | code | 3 |
| quantity | int | 9 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| priority | int | 3 |

Owner: Claims team.
