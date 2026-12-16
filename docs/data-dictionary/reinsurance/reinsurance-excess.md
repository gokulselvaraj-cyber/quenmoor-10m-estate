# Reinsurance Excess

The reinsurance excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open reinsurance excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| reinsurance ref | str | 16 |
| created ts | ts | 26 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| priority | int | 3 |
| expiry date | date | 8 |
| created by | str | 12 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |

Owner: Operations team.
