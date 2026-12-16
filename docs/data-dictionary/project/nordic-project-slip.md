# Nordic Project Slip

The nordic project slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic project slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 10 |
| status code | code | 3 |
| created ts | ts | 26 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Reinsurance team.
