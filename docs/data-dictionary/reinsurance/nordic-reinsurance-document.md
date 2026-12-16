# Nordic Reinsurance Document

Finance reconciles the nordic reinsurance document totals against the ledger at the end of each period.
Every change to a nordic reinsurance document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 10 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
