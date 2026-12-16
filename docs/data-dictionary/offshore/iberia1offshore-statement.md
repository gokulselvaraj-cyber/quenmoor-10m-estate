# Iberia1Offshore Statement

Finance reconciles the iberia1offshore statement totals against the ledger at the end of each period.
Every change to a iberia1offshore statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 16 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| line count | int | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| container count | int | 5 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Underwriting team.
