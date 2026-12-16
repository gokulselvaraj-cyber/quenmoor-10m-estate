# Iberia1Transit Currency

Every change to a iberia1transit currency is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1transit currency totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| settlement date | date | 8 |
| status code | code | 3 |
| voyage ref | str | 16 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Finance team.
