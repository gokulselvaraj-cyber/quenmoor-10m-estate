# Emea Fleet Settlement

Finance reconciles the emea fleet settlement totals against the ledger at the end of each period.
The emea fleet settlement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 16 |
| gross amount | dec | 15 |
| priority | int | 3 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
