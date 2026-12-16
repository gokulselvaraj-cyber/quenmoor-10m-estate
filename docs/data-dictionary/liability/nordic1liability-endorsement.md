# Nordic1Liability Endorsement

The nordic1liability endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the nordic1liability endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
