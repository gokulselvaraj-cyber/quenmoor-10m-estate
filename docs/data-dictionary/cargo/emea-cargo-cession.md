# Emea Cargo Cession

The emea cargo cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea cargo cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| cargo ref | str | 10 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| line count | int | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |

Owner: Finance team.
