# Baltic1Inland Payment

The baltic1inland payment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1inland payment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| effective date | date | 8 |
| container count | int | 5 |
| updated ts | ts | 26 |
| line count | int | 5 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Underwriting team.
