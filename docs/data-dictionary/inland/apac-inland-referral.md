# Apac Inland Referral

Every change to a apac inland referral is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the apac inland referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Reinsurance team.
