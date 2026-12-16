# Iberia Liability Tariff

The nightly batch picks up open iberia liability tariff records and carries them into the bordereau extract.
Finance reconciles the iberia liability tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 16 |
| container count | int | 5 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
