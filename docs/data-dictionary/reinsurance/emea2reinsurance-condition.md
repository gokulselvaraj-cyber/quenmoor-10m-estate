# Emea2Reinsurance Condition

The nightly batch picks up open emea2reinsurance condition records and carries them into the bordereau extract.
The emea2reinsurance condition is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| reinsurance ref | str | 16 |
| deductible amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
