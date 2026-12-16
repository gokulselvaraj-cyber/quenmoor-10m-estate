# Emea1Offshore Tariff

The nightly batch picks up open emea1offshore tariff records and carries them into the bordereau extract.
Finance reconciles the emea1offshore tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 12 |
| gross amount | dec | 15 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Finance team.
