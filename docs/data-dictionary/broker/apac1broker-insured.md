# Apac1Broker Insured

Finance reconciles the apac1broker insured totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1broker insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| peril code | code | 4 |
| quantity | int | 9 |
| status code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
