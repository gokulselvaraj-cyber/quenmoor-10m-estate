# Iberia Transit Condition

Underwriting authority limits apply to the iberia transit condition; amounts above the limit go to a referral queue.
Finance reconciles the iberia transit condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |

Owner: Finance team.
