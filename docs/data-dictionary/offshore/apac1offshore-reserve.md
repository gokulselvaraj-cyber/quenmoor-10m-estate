# Apac1Offshore Reserve

Underwriting authority limits apply to the apac1offshore reserve; amounts above the limit go to a referral queue.
Finance reconciles the apac1offshore reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 16 |
| contact email | str | 80 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Claims team.
