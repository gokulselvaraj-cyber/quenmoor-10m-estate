# Nordic Reinsurance Recovery

The nordic reinsurance recovery is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic reinsurance recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| reinsurance ref | str | 10 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| status code | code | 3 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Claims team.
