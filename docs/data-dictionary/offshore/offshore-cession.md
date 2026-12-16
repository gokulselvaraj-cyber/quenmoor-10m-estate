# Offshore Cession

The offshore cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the offshore cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| offshore ref | str | 16 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.
