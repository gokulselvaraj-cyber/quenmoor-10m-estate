# Iberia Broker Cession

The iberia broker cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia broker cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| broker ref | str | 16 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Claims team.
