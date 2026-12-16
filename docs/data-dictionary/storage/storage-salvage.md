# Storage Salvage

Finance reconciles the storage salvage totals against the ledger at the end of each period.
The nightly batch picks up open storage salvage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| storage ref | str | 16 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| effective date | date | 8 |

Owner: Claims team.
