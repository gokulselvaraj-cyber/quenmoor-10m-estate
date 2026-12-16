# Nordic Inland Retrocession

The nightly batch picks up open nordic inland retrocession records and carries them into the bordereau extract.
Finance reconciles the nordic inland retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Claims team.
