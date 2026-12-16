# Levant Liability Recovery

Finance reconciles the levant liability recovery totals against the ledger at the end of each period.
Every change to a levant liability recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| container count | int | 5 |
| insured name | str | 60 |
| line count | int | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Operations team.
