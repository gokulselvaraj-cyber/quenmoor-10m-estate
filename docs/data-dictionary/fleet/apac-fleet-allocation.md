# Apac Fleet Allocation

The apac fleet allocation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a apac fleet allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| fleet ref | str | 10 |
| status code | code | 3 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |

Owner: Underwriting team.
