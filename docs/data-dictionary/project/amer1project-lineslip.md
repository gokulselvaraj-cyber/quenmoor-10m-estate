# Amer1Project Lineslip

The amer1project lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Operations team.
