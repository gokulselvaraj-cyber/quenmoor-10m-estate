# Levant2Project Bordereau

Finance reconciles the levant2project bordereau totals against the ledger at the end of each period.
Every change to a levant2project bordereau is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| project ref | str | 10 |
| insured name | str | 60 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| cargo class | code | 4 |

Owner: Finance team.
