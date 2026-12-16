# Apac1Fleet Condition

Every change to a apac1fleet condition is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1fleet condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| port of loading | str | 5 |
| status code | code | 3 |
| created by | str | 12 |
| peril code | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Underwriting team.
