# Apac Fleet Policy

Finance reconciles the apac fleet policy totals against the ledger at the end of each period.
Every change to a apac fleet policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| fleet ref | str | 12 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Underwriting team.
