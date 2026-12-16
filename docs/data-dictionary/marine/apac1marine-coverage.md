# Apac1Marine Coverage

The nightly batch picks up open apac1marine coverage records and carries them into the bordereau extract.
The apac1marine coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 12 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| status code | code | 3 |
| created by | str | 12 |
| quantity | int | 9 |

Owner: Underwriting team.
