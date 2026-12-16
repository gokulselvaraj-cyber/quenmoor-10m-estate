# Amer1Inland Deductible

Every change to a amer1inland deductible is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1inland deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| priority | int | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| created by | str | 12 |

Owner: Operations team.
