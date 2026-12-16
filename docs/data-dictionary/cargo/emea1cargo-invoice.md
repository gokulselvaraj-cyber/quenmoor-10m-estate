# Emea1Cargo Invoice

The emea1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.
The emea1cargo invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| cargo ref | str | 12 |
| expiry date | date | 8 |
| line count | int | 5 |
| currency code | code | 3 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| cargo class | code | 4 |

Owner: Reinsurance team.
