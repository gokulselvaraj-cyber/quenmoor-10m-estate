# Baltic1Inland Settlement

The nightly batch picks up open baltic1inland settlement records and carries them into the bordereau extract.
The baltic1inland settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| effective date | date | 8 |
| insured name | str | 60 |
| priority | int | 3 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| created by | str | 12 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
