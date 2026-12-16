# Nordic Fleet Currency

The nordic fleet currency is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic fleet currency records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| fleet ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| container count | int | 5 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Claims team.
