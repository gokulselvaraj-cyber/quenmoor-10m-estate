# Apac1Offshore Treaty

Every change to a apac1offshore treaty is written to the audit table with the user id and a timestamp.
The apac1offshore treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| created by | str | 12 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| country code | code | 2 |

Owner: Finance team.
