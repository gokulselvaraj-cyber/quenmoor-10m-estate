# Apac1Offshore Cancellation

Finance reconciles the apac1offshore cancellation totals against the ledger at the end of each period.
The nightly batch picks up open apac1offshore cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| offshore ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| container count | int | 5 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| peril code | code | 4 |

Owner: Claims team.
