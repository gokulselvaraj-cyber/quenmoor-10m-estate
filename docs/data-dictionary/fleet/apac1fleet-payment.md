# Apac1Fleet Payment

Finance reconciles the apac1fleet payment totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1fleet payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 10 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
