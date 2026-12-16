# Nordic Project Recovery

The nightly batch picks up open nordic project recovery records and carries them into the bordereau extract.
The nordic project recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| priority | int | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |

Owner: Finance team.
