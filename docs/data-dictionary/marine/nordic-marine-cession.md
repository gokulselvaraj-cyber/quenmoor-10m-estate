# Nordic Marine Cession

Finance reconciles the nordic marine cession totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic marine cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 10 |
| peril code | code | 4 |
| vessel name | str | 40 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| updated ts | ts | 26 |

Owner: Claims team.
