# Amer1Offshore Payment

The nightly batch picks up open amer1offshore payment records and carries them into the bordereau extract.
The amer1offshore payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| rate pct | dec | 7 |

Owner: Claims team.
