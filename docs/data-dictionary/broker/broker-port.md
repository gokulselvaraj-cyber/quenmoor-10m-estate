# Broker Port

The broker port is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a broker port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
