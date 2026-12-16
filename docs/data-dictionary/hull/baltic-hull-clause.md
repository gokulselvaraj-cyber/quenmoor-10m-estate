# Baltic Hull Clause

The nightly batch picks up open baltic hull clause records and carries them into the bordereau extract.
Finance reconciles the baltic hull clause totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 10 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |

Owner: Claims team.
