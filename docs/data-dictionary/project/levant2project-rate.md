# Levant2Project Rate

Every change to a levant2project rate is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2project rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| status code | code | 3 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
