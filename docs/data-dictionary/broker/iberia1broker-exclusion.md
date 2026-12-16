# Iberia1Broker Exclusion

Finance reconciles the iberia1broker exclusion totals against the ledger at the end of each period.
Every change to a iberia1broker exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 10 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| container count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| deductible amount | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
