# Amer1Cargo Cession

The nightly batch picks up open amer1cargo cession records and carries them into the bordereau extract.
The amer1cargo cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 16 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| container count | int | 5 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| line count | int | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Finance team.
