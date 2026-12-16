# Apac Inland Renewal

Underwriting authority limits apply to the apac inland renewal; amounts above the limit go to a referral queue.
Every change to a apac inland renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 16 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Claims team.
