# Apac1Hull Tariff

Finance reconciles the apac1hull tariff totals against the ledger at the end of each period.
Every change to a apac1hull tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| line count | int | 5 |
| effective date | date | 8 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| country code | code | 2 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| currency code | code | 3 |

Owner: Finance team.
