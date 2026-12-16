# Emea1Reinsurance Instalment

The emea1reinsurance instalment is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1reinsurance instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| effective date | date | 8 |
| container count | int | 5 |
| line count | int | 5 |
| port of loading | str | 5 |
| rate pct | dec | 7 |

Owner: Operations team.
