# Gulf Liability Coverage

The gulf liability coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf liability coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |

Owner: Claims team.
