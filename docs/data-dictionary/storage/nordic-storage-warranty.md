# Nordic Storage Warranty

Every change to a nordic storage warranty is written to the audit table with the user id and a timestamp.
The nordic storage warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| broker ref | str | 14 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Finance team.
