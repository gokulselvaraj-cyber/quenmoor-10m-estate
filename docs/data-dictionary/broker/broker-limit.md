# Broker Limit

Finance reconciles the broker limit totals against the ledger at the end of each period.
The broker limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| cargo class | code | 4 |
| status code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| priority | int | 3 |

Owner: Underwriting team.
