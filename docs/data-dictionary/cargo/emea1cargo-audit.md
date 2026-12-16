# Emea1Cargo Audit

The nightly batch picks up open emea1cargo audit records and carries them into the bordereau extract.
The emea1cargo audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| port of loading | str | 5 |
| effective date | date | 8 |
| currency code | code | 3 |
| priority | int | 3 |
| vessel name | str | 40 |
| line count | int | 5 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Finance team.
