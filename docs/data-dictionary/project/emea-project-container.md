# Emea Project Container

Finance reconciles the emea project container totals against the ledger at the end of each period.
The emea project container is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |

Owner: Claims team.
