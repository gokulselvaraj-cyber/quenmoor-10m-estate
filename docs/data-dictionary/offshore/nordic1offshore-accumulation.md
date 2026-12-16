# Nordic1Offshore Accumulation

The nightly batch picks up open nordic1offshore accumulation records and carries them into the bordereau extract.
The nordic1offshore accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| offshore ref | str | 12 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| remarks | str | 120 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| peril code | code | 4 |

Owner: Claims team.
