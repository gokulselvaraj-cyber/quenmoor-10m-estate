# Iberia1Reinsurance Currency

Finance reconciles the iberia1reinsurance currency totals against the ledger at the end of each period.
Every change to a iberia1reinsurance currency is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| reinsurance ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| container count | int | 5 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| broker ref | str | 14 |
| quantity | int | 9 |
| expiry date | date | 8 |

Owner: Finance team.
