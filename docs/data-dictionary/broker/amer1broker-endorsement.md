# Amer1Broker Endorsement

Every change to a amer1broker endorsement is written to the audit table with the user id and a timestamp.
Every change to a amer1broker endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| broker ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| created by | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| port of discharge | str | 5 |
| container count | int | 5 |

Owner: Finance team.
