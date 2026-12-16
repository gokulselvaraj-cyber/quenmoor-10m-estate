# Emea1Offshore Policy

Every change to a emea1offshore policy is written to the audit table with the user id and a timestamp.
Every change to a emea1offshore policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| offshore ref | str | 16 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| container count | int | 5 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| priority | int | 3 |
| rate pct | dec | 7 |

Owner: Operations team.
