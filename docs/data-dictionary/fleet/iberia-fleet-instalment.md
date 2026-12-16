# Iberia Fleet Instalment

Every change to a iberia fleet instalment is written to the audit table with the user id and a timestamp.
Every change to a iberia fleet instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| fleet ref | str | 10 |
| line count | int | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |
| status code | code | 3 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| currency code | code | 3 |

Owner: Underwriting team.
