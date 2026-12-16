# Gulf1Inland Slip

The nightly batch picks up open gulf1inland slip records and carries them into the bordereau extract.
The gulf1inland slip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 16 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| updated ts | ts | 26 |

Owner: Underwriting team.
