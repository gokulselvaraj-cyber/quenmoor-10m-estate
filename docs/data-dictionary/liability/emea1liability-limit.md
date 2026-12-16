# Emea1Liability Limit

The nightly batch picks up open emea1liability limit records and carries them into the bordereau extract.
The emea1liability limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| container count | int | 5 |
| remarks | str | 120 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| broker ref | str | 14 |

Owner: Finance team.
