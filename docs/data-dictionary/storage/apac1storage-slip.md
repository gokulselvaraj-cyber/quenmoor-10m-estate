# Apac1Storage Slip

Underwriting authority limits apply to the apac1storage slip; amounts above the limit go to a referral queue.
Every change to a apac1storage slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| container count | int | 5 |
| created by | str | 12 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |

Owner: Underwriting team.
