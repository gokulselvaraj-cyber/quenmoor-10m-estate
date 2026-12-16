# Apac Marine Warranty

Underwriting authority limits apply to the apac marine warranty; amounts above the limit go to a referral queue.
Finance reconciles the apac marine warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 12 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| quantity | int | 9 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| port of loading | str | 5 |

Owner: Claims team.
