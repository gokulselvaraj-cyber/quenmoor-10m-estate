# Apac1Inland Excess

The nightly batch picks up open apac1inland excess records and carries them into the bordereau extract.
The apac1inland excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| currency code | code | 3 |
| peril code | code | 4 |
| country code | code | 2 |
| rate pct | dec | 7 |
| status code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
