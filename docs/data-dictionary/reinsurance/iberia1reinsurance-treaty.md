# Iberia1Reinsurance Treaty

Every change to a iberia1reinsurance treaty is written to the audit table with the user id and a timestamp.
The iberia1reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Claims team.
