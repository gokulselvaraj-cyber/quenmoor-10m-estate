# Iberia1Fleet Settlement

The nightly batch picks up open iberia1fleet settlement records and carries them into the bordereau extract.
The iberia1fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |

Owner: Underwriting team.
