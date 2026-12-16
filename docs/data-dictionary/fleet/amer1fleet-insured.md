# Amer1Fleet Insured

Finance reconciles the amer1fleet insured totals against the ledger at the end of each period.
Every change to a amer1fleet insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| status code | code | 3 |
| peril code | code | 4 |

Owner: Operations team.
