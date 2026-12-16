# Iberia Inland Slip

Finance reconciles the iberia inland slip totals against the ledger at the end of each period.
The iberia inland slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| quantity | int | 9 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
