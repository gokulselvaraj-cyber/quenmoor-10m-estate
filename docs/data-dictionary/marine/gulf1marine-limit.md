# Gulf1Marine Limit

Finance reconciles the gulf1marine limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1marine limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| container count | int | 5 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Claims team.
