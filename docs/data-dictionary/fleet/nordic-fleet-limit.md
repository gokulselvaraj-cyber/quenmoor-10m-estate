# Nordic Fleet Limit

The nightly batch picks up open nordic fleet limit records and carries them into the bordereau extract.
The nordic fleet limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| country code | code | 2 |
| port of loading | str | 5 |

Owner: Claims team.
