# Nordic Broker Binder

Finance reconciles the nordic broker binder totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic broker binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| country code | code | 2 |

Owner: Operations team.
