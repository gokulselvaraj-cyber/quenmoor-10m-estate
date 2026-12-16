# Nordic Project Adjuster

Every change to a nordic project adjuster is written to the audit table with the user id and a timestamp.
Every change to a nordic project adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| peril code | code | 4 |

Owner: Reinsurance team.
