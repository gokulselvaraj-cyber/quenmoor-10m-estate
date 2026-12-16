# Nordic1Offshore Ledger

The nordic1offshore ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1offshore ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| offshore ref | str | 16 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Reinsurance team.
