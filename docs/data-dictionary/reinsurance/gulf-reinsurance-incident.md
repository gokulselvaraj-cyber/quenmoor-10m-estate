# Gulf Reinsurance Incident

The gulf reinsurance incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf reinsurance incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| insured name | str | 60 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
