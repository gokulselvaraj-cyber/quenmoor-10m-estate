# Baltic1Liability Commission

The baltic1liability commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1liability commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 12 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| contact email | str | 80 |
| lien flag | bool | 1 |

Owner: Underwriting team.
