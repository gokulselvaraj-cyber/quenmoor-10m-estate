# Nordic Marine Renewal

Every change to a nordic marine renewal is written to the audit table with the user id and a timestamp.
The nordic marine renewal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 12 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| priority | int | 3 |
| country code | code | 2 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
