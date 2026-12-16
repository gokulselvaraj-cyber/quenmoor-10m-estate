# Baltic Fleet Inspection

Every change to a baltic fleet inspection is written to the audit table with the user id and a timestamp.
The baltic fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 16 |
| line count | int | 5 |
| insured name | str | 60 |
| created ts | ts | 26 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| broker ref | str | 14 |

Owner: Claims team.
