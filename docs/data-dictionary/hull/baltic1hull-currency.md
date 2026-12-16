# Baltic1Hull Currency

The nightly batch picks up open baltic1hull currency records and carries them into the bordereau extract.
The baltic1hull currency is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| voyage ref | str | 16 |
| country code | code | 2 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Underwriting team.
