# Apac1Storage Container

Underwriting authority limits apply to the apac1storage container; amounts above the limit go to a referral queue.
Every change to a apac1storage container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| storage ref | str | 10 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| remarks | str | 120 |

Owner: Underwriting team.
