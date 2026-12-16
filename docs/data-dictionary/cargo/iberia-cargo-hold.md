# Iberia Cargo Hold

Every change to a iberia cargo hold is written to the audit table with the user id and a timestamp.
The iberia cargo hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 10 |
| sum insured | dec | 15 |
| priority | int | 3 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Finance team.
