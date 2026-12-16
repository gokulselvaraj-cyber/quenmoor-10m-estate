# Nordic Fleet Invoice

Underwriting authority limits apply to the nordic fleet invoice; amounts above the limit go to a referral queue.
Finance reconciles the nordic fleet invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| peril code | code | 4 |
| priority | int | 3 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |

Owner: Operations team.
