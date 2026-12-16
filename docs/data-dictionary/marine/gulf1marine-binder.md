# Gulf1Marine Binder

The nightly batch picks up open gulf1marine binder records and carries them into the bordereau extract.
The gulf1marine binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| marine ref | str | 16 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| remarks | str | 120 |
| status code | code | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |

Owner: Finance team.
