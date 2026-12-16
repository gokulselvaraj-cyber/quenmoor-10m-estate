# Offshore Carrier

The offshore carrier is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the offshore carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |

Owner: Reinsurance team.
