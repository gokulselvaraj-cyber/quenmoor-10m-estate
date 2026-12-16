# Baltic Storage Adjuster

Every change to a baltic storage adjuster is written to the audit table with the user id and a timestamp.
Every change to a baltic storage adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| status code | code | 3 |
| treaty ref | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
