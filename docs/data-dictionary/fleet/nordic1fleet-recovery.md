# Nordic1Fleet Recovery

The nightly batch picks up open nordic1fleet recovery records and carries them into the bordereau extract.
The nordic1fleet recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |

Owner: Claims team.
