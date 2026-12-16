# Iberia Project Cession

The iberia project cession is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia project cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |

Owner: Operations team.
