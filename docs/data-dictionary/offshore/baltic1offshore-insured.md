# Baltic1Offshore Insured

The baltic1offshore insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1offshore insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| offshore ref | str | 10 |
| status code | code | 3 |
| voyage ref | str | 16 |
| line count | int | 5 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Reinsurance team.
