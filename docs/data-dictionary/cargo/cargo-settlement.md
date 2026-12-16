# Cargo Settlement

The cargo settlement is created when the broker binds cover and is closed once the final settlement is posted.
The cargo settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| cargo ref | str | 12 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
