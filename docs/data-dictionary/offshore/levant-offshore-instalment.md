# Levant Offshore Instalment

The levant offshore instalment is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a levant offshore instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| offshore ref | str | 16 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| currency code | code | 3 |
| contact email | str | 80 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
