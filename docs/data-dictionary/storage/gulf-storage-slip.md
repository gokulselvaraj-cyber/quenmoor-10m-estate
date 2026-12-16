# Gulf Storage Slip

Every change to a gulf storage slip is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf storage slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| currency code | code | 3 |
| line count | int | 5 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Claims team.
