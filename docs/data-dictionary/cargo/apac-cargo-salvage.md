# Apac Cargo Salvage

Every change to a apac cargo salvage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac cargo salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| cargo ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| gross amount | dec | 15 |

Owner: Claims team.
