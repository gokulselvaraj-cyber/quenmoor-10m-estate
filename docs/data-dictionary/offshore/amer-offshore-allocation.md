# Amer Offshore Allocation

The amer offshore allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer offshore allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Underwriting team.
