# Gulf Marine Manifest

The gulf marine manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf marine manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| country code | code | 2 |
| port of loading | str | 5 |
| remarks | str | 120 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Finance team.
