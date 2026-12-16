# Levant2Marine Tariff

The nightly batch picks up open levant2marine tariff records and carries them into the bordereau extract.
Finance reconciles the levant2marine tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| marine ref | str | 12 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |

Owner: Operations team.
