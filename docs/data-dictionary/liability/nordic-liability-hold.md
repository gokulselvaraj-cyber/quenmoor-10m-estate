# Nordic Liability Hold

The nightly batch picks up open nordic liability hold records and carries them into the bordereau extract.
The nordic liability hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| priority | int | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| port of discharge | str | 5 |

Owner: Finance team.
