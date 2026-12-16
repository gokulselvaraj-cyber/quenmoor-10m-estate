# Nordic Transit Inspection

Every change to a nordic transit inspection is written to the audit table with the user id and a timestamp.
Every change to a nordic transit inspection is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| transit ref | str | 12 |
| updated ts | ts | 26 |
| line count | int | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Claims team.
