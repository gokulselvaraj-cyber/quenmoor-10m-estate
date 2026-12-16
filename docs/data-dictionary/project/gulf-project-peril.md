# Gulf Project Peril

Every change to a gulf project peril is written to the audit table with the user id and a timestamp.
Every change to a gulf project peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| created by | str | 12 |
| port of loading | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| effective date | date | 8 |
| currency code | code | 3 |
| peril code | code | 4 |
| priority | int | 3 |

Owner: Operations team.
