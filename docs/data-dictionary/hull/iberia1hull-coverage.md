# Iberia1Hull Coverage

Finance reconciles the iberia1hull coverage totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1hull coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| hull ref | str | 10 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| priority | int | 3 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| currency code | code | 3 |
| line count | int | 5 |
| voyage ref | str | 16 |

Owner: Operations team.
