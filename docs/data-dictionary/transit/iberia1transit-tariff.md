# Iberia1Transit Tariff

Finance reconciles the iberia1transit tariff totals against the ledger at the end of each period.
The iberia1transit tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| transit ref | str | 10 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
