# Emea2Cargo Recovery

The nightly batch picks up open emea2cargo recovery records and carries them into the bordereau extract.
The emea2cargo recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 16 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| voyage ref | str | 16 |
| container count | int | 5 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| priority | int | 3 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
