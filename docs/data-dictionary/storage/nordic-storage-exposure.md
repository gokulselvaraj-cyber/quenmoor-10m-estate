# Nordic Storage Exposure

The nordic storage exposure is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic storage exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 16 |
| effective date | date | 8 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| vessel name | str | 40 |
| country code | code | 2 |
| status code | code | 3 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
