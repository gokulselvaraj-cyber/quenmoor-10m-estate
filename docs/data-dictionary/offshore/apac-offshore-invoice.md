# Apac Offshore Invoice

Finance reconciles the apac offshore invoice totals against the ledger at the end of each period.
Every change to a apac offshore invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| offshore ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| remarks | str | 120 |
| contact email | str | 80 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| priority | int | 3 |

Owner: Reinsurance team.
