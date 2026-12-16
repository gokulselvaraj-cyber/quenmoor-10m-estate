# Emea Fleet Ledger

The emea fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.
The emea fleet ledger is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| contact email | str | 80 |
| currency code | code | 3 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Operations team.
