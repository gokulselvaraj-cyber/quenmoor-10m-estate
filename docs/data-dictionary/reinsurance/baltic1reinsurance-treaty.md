# Baltic1Reinsurance Treaty

Every change to a baltic1reinsurance treaty is written to the audit table with the user id and a timestamp.
The baltic1reinsurance treaty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| priority | int | 3 |
| created ts | ts | 26 |

Owner: Claims team.
