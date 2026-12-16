# Iberia Project Rate

Every change to a iberia project rate is written to the audit table with the user id and a timestamp.
The iberia project rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| project ref | str | 12 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| insured name | str | 60 |
| currency code | code | 3 |
| container count | int | 5 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |

Owner: Underwriting team.
