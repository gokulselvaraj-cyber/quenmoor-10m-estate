# Apac1Storage Route

Finance reconciles the apac1storage route totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1storage route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| currency code | code | 3 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Underwriting team.
