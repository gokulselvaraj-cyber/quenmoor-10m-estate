# Apac1Reinsurance Deductible

Underwriting authority limits apply to the apac1reinsurance deductible; amounts above the limit go to a referral queue.
Every change to a apac1reinsurance deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| currency code | code | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Operations team.
