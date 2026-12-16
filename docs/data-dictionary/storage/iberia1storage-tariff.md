# Iberia1Storage Tariff

The nightly batch picks up open iberia1storage tariff records and carries them into the bordereau extract.
Finance reconciles the iberia1storage tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| storage ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |

Owner: Finance team.
