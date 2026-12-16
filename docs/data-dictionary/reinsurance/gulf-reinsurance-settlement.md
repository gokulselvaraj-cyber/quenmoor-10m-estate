# Gulf Reinsurance Settlement

Every change to a gulf reinsurance settlement is written to the audit table with the user id and a timestamp.
Every change to a gulf reinsurance settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| reinsurance ref | str | 10 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| broker ref | str | 14 |
| created by | str | 12 |
| status code | code | 3 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Claims team.
