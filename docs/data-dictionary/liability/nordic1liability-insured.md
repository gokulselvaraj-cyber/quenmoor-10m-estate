# Nordic1Liability Insured

Every change to a nordic1liability insured is written to the audit table with the user id and a timestamp.
The nordic1liability insured is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| liability ref | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| settlement date | date | 8 |
| created by | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| country code | code | 2 |

Owner: Claims team.
