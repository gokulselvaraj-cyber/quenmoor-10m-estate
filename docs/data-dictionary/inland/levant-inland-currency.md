# Levant Inland Currency

Every change to a levant inland currency is written to the audit table with the user id and a timestamp.
Finance reconciles the levant inland currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| currency code | code | 3 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| cargo class | code | 4 |
| priority | int | 3 |
| expiry date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
