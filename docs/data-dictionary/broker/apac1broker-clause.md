# Apac1Broker Clause

Every change to a apac1broker clause is written to the audit table with the user id and a timestamp.
The apac1broker clause is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
