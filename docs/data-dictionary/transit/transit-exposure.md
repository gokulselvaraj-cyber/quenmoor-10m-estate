# Transit Exposure

The nightly batch picks up open transit exposure records and carries them into the bordereau extract.
The transit exposure is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| container count | int | 5 |
| quantity | int | 9 |
| peril code | code | 4 |
| priority | int | 3 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| status code | code | 3 |
| country code | code | 2 |

Owner: Operations team.
