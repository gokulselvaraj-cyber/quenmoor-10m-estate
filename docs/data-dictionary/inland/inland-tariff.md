# Inland Tariff

Every change to a inland tariff is written to the audit table with the user id and a timestamp.
Finance reconciles the inland tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| effective date | date | 8 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Finance team.
