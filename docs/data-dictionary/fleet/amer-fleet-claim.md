# Amer Fleet Claim

Finance reconciles the amer fleet claim totals against the ledger at the end of each period.
Every change to a amer fleet claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| fleet ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| currency code | code | 3 |

Owner: Operations team.
