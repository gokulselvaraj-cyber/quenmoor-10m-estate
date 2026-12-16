# Baltic Inland Renewal

Every change to a baltic inland renewal is written to the audit table with the user id and a timestamp.
Every change to a baltic inland renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| inland ref | str | 10 |
| peril code | code | 4 |
| broker ref | str | 14 |
| approved flag | bool | 1 |
| created by | str | 12 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| currency code | code | 3 |
| effective date | date | 8 |
| container count | int | 5 |

Owner: Operations team.
