# Emea1Inland Salvage

Finance reconciles the emea1inland salvage totals against the ledger at the end of each period.
Every change to a emea1inland salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 10 |
| contact email | str | 80 |
| container count | int | 5 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| line count | int | 5 |

Owner: Finance team.
