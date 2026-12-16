# Apac1Cargo Container

Every change to a apac1cargo container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1cargo container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| port of loading | str | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| status code | code | 3 |
| effective date | date | 8 |

Owner: Underwriting team.
