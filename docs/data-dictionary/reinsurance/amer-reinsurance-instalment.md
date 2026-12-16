# Amer Reinsurance Instalment

Finance reconciles the amer reinsurance instalment totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer reinsurance instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| peril code | code | 4 |
| expiry date | date | 8 |
| status code | code | 3 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| line count | int | 5 |

Owner: Finance team.
