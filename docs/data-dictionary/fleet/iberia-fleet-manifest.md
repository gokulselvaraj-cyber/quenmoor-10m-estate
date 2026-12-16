# Iberia Fleet Manifest

The iberia fleet manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia fleet manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| fleet ref | str | 10 |
| peril code | code | 4 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| priority | int | 3 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Operations team.
