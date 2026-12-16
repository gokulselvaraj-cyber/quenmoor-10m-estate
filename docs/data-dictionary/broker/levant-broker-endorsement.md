# Levant Broker Endorsement

The levant broker endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant broker endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| country code | code | 2 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| peril code | code | 4 |

Owner: Operations team.
