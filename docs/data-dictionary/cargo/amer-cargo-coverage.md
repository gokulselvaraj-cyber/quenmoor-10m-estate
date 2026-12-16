# Amer Cargo Coverage

The amer cargo coverage is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer cargo coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| line count | int | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Underwriting team.
