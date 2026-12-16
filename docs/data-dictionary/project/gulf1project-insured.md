# Gulf1Project Insured

The gulf1project insured is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1project insured records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 12 |
| line count | int | 5 |
| created ts | ts | 26 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| container count | int | 5 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| deductible amount | dec | 15 |

Owner: Claims team.
