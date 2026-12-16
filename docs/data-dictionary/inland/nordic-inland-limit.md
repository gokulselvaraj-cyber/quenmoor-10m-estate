# Nordic Inland Limit

The nordic inland limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic inland limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| inland ref | str | 16 |
| currency code | code | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| priority | int | 3 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |

Owner: Underwriting team.
