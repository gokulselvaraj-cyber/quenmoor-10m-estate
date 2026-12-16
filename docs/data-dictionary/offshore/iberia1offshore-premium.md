# Iberia1Offshore Premium

The iberia1offshore premium is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1offshore premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 10 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Reinsurance team.
