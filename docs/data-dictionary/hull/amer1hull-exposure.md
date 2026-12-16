# Amer1Hull Exposure

The amer1hull exposure is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer1hull exposure records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| hull ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| quantity | int | 9 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |

Owner: Operations team.
