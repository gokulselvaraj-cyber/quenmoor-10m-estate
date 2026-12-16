# Apac1Cargo Invoice

The apac1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.
The apac1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 16 |
| container count | int | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Underwriting team.
