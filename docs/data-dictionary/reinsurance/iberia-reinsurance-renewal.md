# Iberia Reinsurance Renewal

Every change to a iberia reinsurance renewal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia reinsurance renewal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 10 |
| gross amount | dec | 15 |
| container count | int | 5 |
| broker ref | str | 14 |
| priority | int | 3 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| currency code | code | 3 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
