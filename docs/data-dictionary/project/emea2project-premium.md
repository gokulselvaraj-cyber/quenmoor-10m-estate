# Emea2Project Premium

The emea2project premium is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea2project premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| project ref | str | 10 |
| container count | int | 5 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| priority | int | 3 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Claims team.
