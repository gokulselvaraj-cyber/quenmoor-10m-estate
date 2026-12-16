# Nordic Inland Invoice

The nordic inland invoice is created when the broker binds cover and is closed once the final settlement is posted.
The nordic inland invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| vessel name | str | 40 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| country code | code | 2 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| priority | int | 3 |
| status code | code | 3 |

Owner: Operations team.
