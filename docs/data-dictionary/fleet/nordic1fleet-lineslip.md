# Nordic1Fleet Lineslip

The nightly batch picks up open nordic1fleet lineslip records and carries them into the bordereau extract.
The nordic1fleet lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Operations team.
