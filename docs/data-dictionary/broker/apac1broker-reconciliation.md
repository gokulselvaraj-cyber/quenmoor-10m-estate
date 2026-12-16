# Apac1Broker Reconciliation

Finance reconciles the apac1broker reconciliation totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac1broker reconciliation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| broker ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| container count | int | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| line count | int | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
