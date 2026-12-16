# Nordic1Liability Tariff

Finance reconciles the nordic1liability tariff totals against the ledger at the end of each period.
The nightly batch picks up open nordic1liability tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 10 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| created by | str | 12 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| broker ref | str | 14 |
| line count | int | 5 |

Owner: Underwriting team.
