# Liability Lineslip

Finance reconciles the liability lineslip totals against the ledger at the end of each period.
Underwriting authority limits apply to the liability lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 10 |
| insured name | str | 60 |
| status code | code | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Finance team.
