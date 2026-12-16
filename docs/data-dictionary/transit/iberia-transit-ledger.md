# Iberia Transit Ledger

Finance reconciles the iberia transit ledger totals against the ledger at the end of each period.
The iberia transit ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| transit ref | str | 10 |
| created by | str | 12 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Finance team.
