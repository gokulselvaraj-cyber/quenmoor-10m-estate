# Apac1Marine Allocation

Finance reconciles the apac1marine allocation totals against the ledger at the end of each period.
The nightly batch picks up open apac1marine allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| marine ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Operations team.
