# Levant2Offshore Coverage

The levant2offshore coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant2offshore coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| offshore ref | str | 16 |
| broker ref | str | 14 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| peril code | code | 4 |
| line count | int | 5 |
| net amount | dec | 15 |

Owner: Finance team.
