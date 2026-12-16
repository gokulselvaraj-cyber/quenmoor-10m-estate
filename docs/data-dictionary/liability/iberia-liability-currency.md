# Iberia Liability Currency

Every change to a iberia liability currency is written to the audit table with the user id and a timestamp.
The iberia liability currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| liability ref | str | 16 |
| priority | int | 3 |
| broker ref | str | 14 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| created ts | ts | 26 |

Owner: Reinsurance team.
