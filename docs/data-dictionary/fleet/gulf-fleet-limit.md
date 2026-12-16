# Gulf Fleet Limit

Underwriting authority limits apply to the gulf fleet limit; amounts above the limit go to a referral queue.
Finance reconciles the gulf fleet limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 10 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| country code | code | 2 |
| cargo class | code | 4 |

Owner: Finance team.
