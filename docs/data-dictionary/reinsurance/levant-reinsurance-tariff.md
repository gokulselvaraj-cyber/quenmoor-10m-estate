# Levant Reinsurance Tariff

Finance reconciles the levant reinsurance tariff totals against the ledger at the end of each period.
The levant reinsurance tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| reinsurance ref | str | 12 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Claims team.
