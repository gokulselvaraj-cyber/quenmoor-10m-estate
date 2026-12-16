# Apac1Project Container

Every change to a apac1project container is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac1project container; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 10 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| peril code | code | 4 |

Owner: Claims team.
