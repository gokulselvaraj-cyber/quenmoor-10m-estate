# Iberia1Broker Reserve

Every change to a iberia1broker reserve is written to the audit table with the user id and a timestamp.
Every change to a iberia1broker reserve is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| currency code | code | 3 |
| priority | int | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| remarks | str | 120 |

Owner: Reinsurance team.
