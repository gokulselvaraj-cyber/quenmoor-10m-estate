# Amer1Broker Excess

Finance reconciles the amer1broker excess totals against the ledger at the end of each period.
Every change to a amer1broker excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| port of loading | str | 5 |
| insured name | str | 60 |
| status code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| quantity | int | 9 |

Owner: Operations team.
