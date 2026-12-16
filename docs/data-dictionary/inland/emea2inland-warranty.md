# Emea2Inland Warranty

The nightly batch picks up open emea2inland warranty records and carries them into the bordereau extract.
The emea2inland warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 10 |
| settlement date | date | 8 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| country code | code | 2 |
| cargo class | code | 4 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Underwriting team.
