# Amer1Inland Cancellation

Every change to a amer1inland cancellation is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1inland cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| inland ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| net amount | dec | 15 |

Owner: Operations team.
