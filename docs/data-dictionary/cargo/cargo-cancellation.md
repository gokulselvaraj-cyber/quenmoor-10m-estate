# Cargo Cancellation

The cargo cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open cargo cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Finance team.
