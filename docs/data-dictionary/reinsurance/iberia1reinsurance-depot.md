# Iberia1Reinsurance Depot

Every change to a iberia1reinsurance depot is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1reinsurance depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| cargo class | code | 4 |

Owner: Finance team.
