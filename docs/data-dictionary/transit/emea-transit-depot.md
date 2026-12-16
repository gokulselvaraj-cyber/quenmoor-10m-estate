# Emea Transit Depot

Every change to a emea transit depot is written to the audit table with the user id and a timestamp.
The emea transit depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 10 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| insured name | str | 60 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| country code | code | 2 |
| voyage ref | str | 16 |
| settlement date | date | 8 |

Owner: Reinsurance team.
