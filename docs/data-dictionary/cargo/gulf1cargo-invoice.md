# Gulf1Cargo Invoice

The gulf1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1cargo invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 10 |
| status code | code | 3 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| country code | code | 2 |
| net amount | dec | 15 |
| rate pct | dec | 7 |

Owner: Claims team.
