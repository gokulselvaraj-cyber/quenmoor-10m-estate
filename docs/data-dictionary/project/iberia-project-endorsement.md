# Iberia Project Endorsement

Every change to a iberia project endorsement is written to the audit table with the user id and a timestamp.
The iberia project endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| project ref | str | 10 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| remarks | str | 120 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| quantity | int | 9 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Reinsurance team.
