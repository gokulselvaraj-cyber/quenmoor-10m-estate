# Gulf1Fleet Lineslip

The nightly batch picks up open gulf1fleet lineslip records and carries them into the bordereau extract.
The gulf1fleet lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| fleet ref | str | 10 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| currency code | code | 3 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| priority | int | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Operations team.
