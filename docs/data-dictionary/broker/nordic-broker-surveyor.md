# Nordic Broker Surveyor

Every change to a nordic broker surveyor is written to the audit table with the user id and a timestamp.
The nordic broker surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| line count | int | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| priority | int | 3 |
| rate pct | dec | 7 |
| currency code | code | 3 |

Owner: Claims team.
