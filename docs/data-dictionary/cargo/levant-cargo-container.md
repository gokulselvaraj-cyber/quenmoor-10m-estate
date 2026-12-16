# Levant Cargo Container

Every change to a levant cargo container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant cargo container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| status code | code | 3 |

Owner: Reinsurance team.
