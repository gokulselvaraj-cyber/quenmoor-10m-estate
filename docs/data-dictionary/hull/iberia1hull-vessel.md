# Iberia1Hull Vessel

Every change to a iberia1hull vessel is written to the audit table with the user id and a timestamp.
The iberia1hull vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| hull ref | str | 12 |
| expiry date | date | 8 |
| container count | int | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |

Owner: Operations team.
