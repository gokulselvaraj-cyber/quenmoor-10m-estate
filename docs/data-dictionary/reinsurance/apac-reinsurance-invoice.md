# Apac Reinsurance Invoice

Finance reconciles the apac reinsurance invoice totals against the ledger at the end of each period.
The apac reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |

Owner: Claims team.
