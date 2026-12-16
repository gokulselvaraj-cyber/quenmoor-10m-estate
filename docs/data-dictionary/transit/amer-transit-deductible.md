# Amer Transit Deductible

The nightly batch picks up open amer transit deductible records and carries them into the bordereau extract.
The amer transit deductible is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| transit ref | str | 10 |
| status code | code | 3 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| priority | int | 3 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Operations team.
