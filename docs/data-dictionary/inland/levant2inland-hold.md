# Levant2Inland Hold

The levant2inland hold is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2inland hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 16 |
| container count | int | 5 |
| country code | code | 2 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |

Owner: Finance team.
