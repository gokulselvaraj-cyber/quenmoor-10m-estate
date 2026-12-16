# Nordic Cargo Deductible

Finance reconciles the nordic cargo deductible totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic cargo deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| port of discharge | str | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
