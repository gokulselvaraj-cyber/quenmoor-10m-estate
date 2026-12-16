# Levant Liability Rate

Finance reconciles the levant liability rate totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant liability rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| status code | code | 3 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
