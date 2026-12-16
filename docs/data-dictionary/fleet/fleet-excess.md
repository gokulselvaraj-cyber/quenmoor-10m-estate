# Fleet Excess

The fleet excess is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a fleet excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| priority | int | 3 |

Owner: Operations team.
