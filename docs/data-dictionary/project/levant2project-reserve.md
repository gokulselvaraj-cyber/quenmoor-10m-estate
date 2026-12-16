# Levant2Project Reserve

Underwriting authority limits apply to the levant2project reserve; amounts above the limit go to a referral queue.
Finance reconciles the levant2project reserve totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |

Owner: Claims team.
