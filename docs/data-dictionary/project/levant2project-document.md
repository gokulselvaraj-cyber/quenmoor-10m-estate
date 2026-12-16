# Levant2Project Document

Every change to a levant2project document is written to the audit table with the user id and a timestamp.
The levant2project document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 10 |
| quantity | int | 9 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| container count | int | 5 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| broker ref | str | 14 |

Owner: Operations team.
