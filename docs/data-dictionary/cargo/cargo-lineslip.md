# Cargo Lineslip

The nightly batch picks up open cargo lineslip records and carries them into the bordereau extract.
The cargo lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| cargo ref | str | 10 |
| net amount | dec | 15 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Underwriting team.
