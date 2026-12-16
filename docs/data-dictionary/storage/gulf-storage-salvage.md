# Gulf Storage Salvage

The nightly batch picks up open gulf storage salvage records and carries them into the bordereau extract.
The gulf storage salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| insured name | str | 60 |
| port of loading | str | 5 |
| priority | int | 3 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| line count | int | 5 |

Owner: Underwriting team.
