# Baltic1Liability Rate

Every change to a baltic1liability rate is written to the audit table with the user id and a timestamp.
Every change to a baltic1liability rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| container count | int | 5 |

Owner: Claims team.
