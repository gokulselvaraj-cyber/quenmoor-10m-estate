# Nordic Inland Premium

Every change to a nordic inland premium is written to the audit table with the user id and a timestamp.
Every change to a nordic inland premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| insured name | str | 60 |

Owner: Claims team.
