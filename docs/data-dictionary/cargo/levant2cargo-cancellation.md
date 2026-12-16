# Levant2Cargo Cancellation

The nightly batch picks up open levant2cargo cancellation records and carries them into the bordereau extract.
Finance reconciles the levant2cargo cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 10 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| line count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| currency code | code | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |

Owner: Operations team.
