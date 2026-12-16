# Levant Storage Currency

The levant storage currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant storage currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
