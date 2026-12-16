# Liability Currency

Underwriting authority limits apply to the liability currency; amounts above the limit go to a referral queue.
Finance reconciles the liability currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 10 |
| gross amount | dec | 15 |
| created by | str | 12 |
| status code | code | 3 |
| currency code | code | 3 |
| insured name | str | 60 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| cargo class | code | 4 |

Owner: Operations team.
