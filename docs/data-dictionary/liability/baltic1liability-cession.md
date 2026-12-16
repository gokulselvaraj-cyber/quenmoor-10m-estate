# Baltic1Liability Cession

Finance reconciles the baltic1liability cession totals against the ledger at the end of each period.
The nightly batch picks up open baltic1liability cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 16 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| created by | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
