# Nordic1Inland Retrocession

Every change to a nordic1inland retrocession is written to the audit table with the user id and a timestamp.
The nordic1inland retrocession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| peril code | code | 4 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
