# Levant2Hull Tariff

The nightly batch picks up open levant2hull tariff records and carries them into the bordereau extract.
Finance reconciles the levant2hull tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 10 |
| vessel name | str | 40 |
| peril code | code | 4 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
