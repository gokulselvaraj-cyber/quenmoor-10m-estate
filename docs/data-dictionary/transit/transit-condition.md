# Transit Condition

The nightly batch picks up open transit condition records and carries them into the bordereau extract.
The transit condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 16 |
| expiry date | date | 8 |
| priority | int | 3 |
| status code | code | 3 |
| country code | code | 2 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| created by | str | 12 |

Owner: Underwriting team.
