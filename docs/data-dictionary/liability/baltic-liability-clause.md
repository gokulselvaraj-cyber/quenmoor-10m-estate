# Baltic Liability Clause

The baltic liability clause is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic liability clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| liability ref | str | 12 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| currency code | code | 3 |

Owner: Operations team.
