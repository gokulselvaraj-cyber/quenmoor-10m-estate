# Levant Cargo Route

Every change to a levant cargo route is written to the audit table with the user id and a timestamp.
Finance reconciles the levant cargo route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| cargo ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
