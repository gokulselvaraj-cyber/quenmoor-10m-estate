# Levant2Broker Document

Every change to a levant2broker document is written to the audit table with the user id and a timestamp.
The levant2broker document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 12 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| container count | int | 5 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| priority | int | 3 |
| tax amount | dec | 13 |

Owner: Finance team.
