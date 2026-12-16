# Iberia1Inland Port

Underwriting authority limits apply to the iberia1inland port; amounts above the limit go to a referral queue.
Finance reconciles the iberia1inland port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| priority | int | 3 |
| remarks | str | 120 |
| quantity | int | 9 |
| container count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
