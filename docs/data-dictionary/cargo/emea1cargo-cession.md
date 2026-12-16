# Emea1Cargo Cession

The emea1cargo cession is created when the broker binds cover and is closed once the final settlement is posted.
The emea1cargo cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 12 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
