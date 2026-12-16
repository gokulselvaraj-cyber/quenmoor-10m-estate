# Storage Voyage

Every change to a storage voyage is written to the audit table with the user id and a timestamp.
Finance reconciles the storage voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 16 |
| approved flag | bool | 1 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Operations team.
