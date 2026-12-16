# Iberia1Broker Commission

The iberia1broker commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia1broker commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 10 |
| peril code | code | 4 |
| created by | str | 12 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| line count | int | 5 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| country code | code | 2 |

Owner: Finance team.
