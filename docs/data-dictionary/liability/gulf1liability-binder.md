# Gulf1Liability Binder

Underwriting authority limits apply to the gulf1liability binder; amounts above the limit go to a referral queue.
Finance reconciles the gulf1liability binder totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 12 |
| lien flag | bool | 1 |
| status code | code | 3 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
