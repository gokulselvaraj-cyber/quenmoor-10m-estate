# Amer1Fleet Renewal

Finance reconciles the amer1fleet renewal totals against the ledger at the end of each period.
Every change to a amer1fleet renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| fleet ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
