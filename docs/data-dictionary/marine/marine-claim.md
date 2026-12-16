# Marine Claim

Finance reconciles the marine claim totals against the ledger at the end of each period.
Underwriting authority limits apply to the marine claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
