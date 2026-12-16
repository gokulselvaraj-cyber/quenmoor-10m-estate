# Amer1Marine Limit

Underwriting authority limits apply to the amer1marine limit; amounts above the limit go to a referral queue.
Finance reconciles the amer1marine limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| net amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| peril code | code | 4 |

Owner: Operations team.
