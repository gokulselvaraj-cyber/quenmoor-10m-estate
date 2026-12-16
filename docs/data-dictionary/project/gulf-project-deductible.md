# Gulf Project Deductible

The gulf project deductible is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf project deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| project ref | str | 16 |
| line count | int | 5 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| priority | int | 3 |
| effective date | date | 8 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| country code | code | 2 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| created by | str | 12 |
| expiry date | date | 8 |

Owner: Claims team.
