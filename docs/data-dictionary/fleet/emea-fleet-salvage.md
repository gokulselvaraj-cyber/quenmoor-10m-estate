# Emea Fleet Salvage

The emea fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.
The emea fleet salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 12 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| line count | int | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| priority | int | 3 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
