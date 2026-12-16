# Gulf1Offshore Voyage

The nightly batch picks up open gulf1offshore voyage records and carries them into the bordereau extract.
The gulf1offshore voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 10 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| priority | int | 3 |
| effective date | date | 8 |
| container count | int | 5 |
| port of loading | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |

Owner: Finance team.
