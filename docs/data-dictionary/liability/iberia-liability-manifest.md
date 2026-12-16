# Iberia Liability Manifest

The iberia liability manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia liability manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |

Owner: Operations team.
