# Iberia1Offshore Document

The iberia1offshore document is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1offshore document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| offshore ref | str | 10 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| country code | code | 2 |
| expiry date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Operations team.
