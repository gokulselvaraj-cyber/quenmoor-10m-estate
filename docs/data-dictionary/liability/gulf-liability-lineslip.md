# Gulf Liability Lineslip

The nightly batch picks up open gulf liability lineslip records and carries them into the bordereau extract.
The gulf liability lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| liability ref | str | 16 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| insured name | str | 60 |

Owner: Finance team.
