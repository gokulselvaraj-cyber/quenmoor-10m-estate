# Baltic1Reinsurance Coverage

The baltic1reinsurance coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1reinsurance coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 12 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| country code | code | 2 |

Owner: Finance team.
