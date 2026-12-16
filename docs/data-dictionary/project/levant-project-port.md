# Levant Project Port

The levant project port is created when the broker binds cover and is closed once the final settlement is posted.
The levant project port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| project ref | str | 10 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| currency code | code | 3 |
| port of loading | str | 5 |
| peril code | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| quantity | int | 9 |

Owner: Operations team.
