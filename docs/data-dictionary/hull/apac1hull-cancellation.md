# Apac1Hull Cancellation

Underwriting authority limits apply to the apac1hull cancellation; amounts above the limit go to a referral queue.
Finance reconciles the apac1hull cancellation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| hull ref | str | 12 |
| container count | int | 5 |
| peril code | code | 4 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |

Owner: Underwriting team.
