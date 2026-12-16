# Gulf Broker Excess

The gulf broker excess is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf broker excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| remarks | str | 120 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| port of loading | str | 5 |

Owner: Operations team.
