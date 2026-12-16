# Storage Warranty

The nightly batch picks up open storage warranty records and carries them into the bordereau extract.
Finance reconciles the storage warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| peril code | code | 4 |

Owner: Claims team.
