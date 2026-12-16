# Gulf Inland Deductible

The nightly batch picks up open gulf inland deductible records and carries them into the bordereau extract.
The gulf inland deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| container count | int | 5 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| remarks | str | 120 |
| effective date | date | 8 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Finance team.
