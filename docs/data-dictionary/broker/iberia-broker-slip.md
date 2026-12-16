# Iberia Broker Slip

Finance reconciles the iberia broker slip totals against the ledger at the end of each period.
The iberia broker slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| line count | int | 5 |
| priority | int | 3 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| effective date | date | 8 |

Owner: Operations team.
