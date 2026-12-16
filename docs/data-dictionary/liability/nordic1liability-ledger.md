# Nordic1Liability Ledger

The nordic1liability ledger is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1liability ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| container count | int | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| peril code | code | 4 |
| insured name | str | 60 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
