# Gulf Hull Depot

Underwriting authority limits apply to the gulf hull depot; amounts above the limit go to a referral queue.
Finance reconciles the gulf hull depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 12 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| status code | code | 3 |
| country code | code | 2 |
| contact email | str | 80 |
| effective date | date | 8 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Operations team.
