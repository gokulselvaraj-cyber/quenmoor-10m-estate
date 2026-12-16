# Baltic1Offshore Clause

Finance reconciles the baltic1offshore clause totals against the ledger at the end of each period.
The nightly batch picks up open baltic1offshore clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |

Owner: Claims team.
