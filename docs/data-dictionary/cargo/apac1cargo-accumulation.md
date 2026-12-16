# Apac1Cargo Accumulation

Finance reconciles the apac1cargo accumulation totals against the ledger at the end of each period.
The apac1cargo accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |

Owner: Underwriting team.
