# Nordic Broker Reserve

The nightly batch picks up open nordic broker reserve records and carries them into the bordereau extract.
The nordic broker reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Underwriting team.
