# Emea1Fleet Accumulation

Finance reconciles the emea1fleet accumulation totals against the ledger at the end of each period.
The emea1fleet accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| fleet ref | str | 12 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| lien flag | bool | 1 |

Owner: Claims team.
