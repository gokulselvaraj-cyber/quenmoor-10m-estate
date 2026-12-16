# Nordic1Offshore Vessel

The nordic1offshore vessel is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1offshore vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 10 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
