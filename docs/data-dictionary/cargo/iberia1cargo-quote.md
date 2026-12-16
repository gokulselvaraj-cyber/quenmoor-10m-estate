# Iberia1Cargo Quote

The iberia1cargo quote is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1cargo quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| effective date | date | 8 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Underwriting team.
