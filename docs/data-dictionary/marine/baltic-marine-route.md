# Baltic Marine Route

Underwriting authority limits apply to the baltic marine route; amounts above the limit go to a referral queue.
The baltic marine route is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| created ts | ts | 26 |

Owner: Underwriting team.
