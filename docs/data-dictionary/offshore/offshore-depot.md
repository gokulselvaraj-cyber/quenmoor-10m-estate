# Offshore Depot

The offshore depot is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the offshore depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| port of loading | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Finance team.
