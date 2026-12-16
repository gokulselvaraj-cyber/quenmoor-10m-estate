# Storage Deductible

Finance reconciles the storage deductible totals against the ledger at the end of each period.
The nightly batch picks up open storage deductible records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
