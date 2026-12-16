# Iberia Hull Document

Finance reconciles the iberia hull document totals against the ledger at the end of each period.
The iberia hull document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| insured name | str | 60 |
| contact email | str | 80 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
