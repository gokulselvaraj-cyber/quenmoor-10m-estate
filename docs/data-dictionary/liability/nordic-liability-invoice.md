# Nordic Liability Invoice

Finance reconciles the nordic liability invoice totals against the ledger at the end of each period.
The nightly batch picks up open nordic liability invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| contact email | str | 80 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
