# Amer Offshore Exclusion

The amer offshore exclusion is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer offshore exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| offshore ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
