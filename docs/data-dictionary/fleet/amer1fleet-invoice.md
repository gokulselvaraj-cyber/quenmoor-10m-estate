# Amer1Fleet Invoice

The amer1fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.
The amer1fleet invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| fleet ref | str | 12 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Operations team.
