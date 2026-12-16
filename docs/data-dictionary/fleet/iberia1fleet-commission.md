# Iberia1Fleet Commission

Finance reconciles the iberia1fleet commission totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1fleet commission; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| container count | int | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Claims team.
