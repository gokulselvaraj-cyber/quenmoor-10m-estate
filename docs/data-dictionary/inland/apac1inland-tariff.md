# Apac1Inland Tariff

Finance reconciles the apac1inland tariff totals against the ledger at the end of each period.
Every change to a apac1inland tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 16 |
| effective date | date | 8 |
| line count | int | 5 |
| expiry date | date | 8 |
| container count | int | 5 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| created ts | ts | 26 |

Owner: Finance team.
