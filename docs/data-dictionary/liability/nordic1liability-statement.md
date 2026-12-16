# Nordic1Liability Statement

The nightly batch picks up open nordic1liability statement records and carries them into the bordereau extract.
The nordic1liability statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| container count | int | 5 |
| contact email | str | 80 |
| cargo class | code | 4 |

Owner: Finance team.
