# Gulf Inland Incident

The gulf inland incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf inland incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| peril code | code | 4 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| country code | code | 2 |
| expiry date | date | 8 |

Owner: Finance team.
