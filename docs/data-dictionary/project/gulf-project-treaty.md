# Gulf Project Treaty

Finance reconciles the gulf project treaty totals against the ledger at the end of each period.
The gulf project treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| project ref | str | 10 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| quantity | int | 9 |

Owner: Claims team.
