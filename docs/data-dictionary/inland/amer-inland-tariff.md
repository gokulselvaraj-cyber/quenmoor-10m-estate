# Amer Inland Tariff

Finance reconciles the amer inland tariff totals against the ledger at the end of each period.
The amer inland tariff is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Operations team.
