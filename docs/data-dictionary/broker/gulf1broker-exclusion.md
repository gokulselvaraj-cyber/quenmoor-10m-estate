# Gulf1Broker Exclusion

Finance reconciles the gulf1broker exclusion totals against the ledger at the end of each period.
Every change to a gulf1broker exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 16 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| effective date | date | 8 |
| line count | int | 5 |
| created by | str | 12 |

Owner: Operations team.
