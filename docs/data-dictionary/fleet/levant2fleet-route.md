# Levant2Fleet Route

Finance reconciles the levant2fleet route totals against the ledger at the end of each period.
Underwriting authority limits apply to the levant2fleet route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| fleet ref | str | 12 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |

Owner: Finance team.
