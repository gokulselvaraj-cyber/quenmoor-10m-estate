# Baltic Liability Binder

The nightly batch picks up open baltic liability binder records and carries them into the bordereau extract.
Finance reconciles the baltic liability binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| priority | int | 3 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
