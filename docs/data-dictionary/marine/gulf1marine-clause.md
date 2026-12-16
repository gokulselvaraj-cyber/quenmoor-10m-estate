# Gulf1Marine Clause

Underwriting authority limits apply to the gulf1marine clause; amounts above the limit go to a referral queue.
Finance reconciles the gulf1marine clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| marine ref | str | 10 |
| created ts | ts | 26 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| expiry date | date | 8 |

Owner: Underwriting team.
