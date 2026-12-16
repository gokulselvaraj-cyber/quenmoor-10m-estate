# Iberia Fleet Hold

Every change to a iberia fleet hold is written to the audit table with the user id and a timestamp.
The iberia fleet hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| quantity | int | 9 |
| created by | str | 12 |
| container count | int | 5 |
| country code | code | 2 |

Owner: Operations team.
