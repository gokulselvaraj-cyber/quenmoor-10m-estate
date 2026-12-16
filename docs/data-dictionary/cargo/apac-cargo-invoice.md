# Apac Cargo Invoice

Finance reconciles the apac cargo invoice totals against the ledger at the end of each period.
Finance reconciles the apac cargo invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| created by | str | 12 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |

Owner: Operations team.
