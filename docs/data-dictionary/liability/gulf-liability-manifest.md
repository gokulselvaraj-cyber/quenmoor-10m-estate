# Gulf Liability Manifest

The nightly batch picks up open gulf liability manifest records and carries them into the bordereau extract.
The gulf liability manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| port of discharge | str | 5 |
| line count | int | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| peril code | code | 4 |
| cargo class | code | 4 |

Owner: Claims team.
