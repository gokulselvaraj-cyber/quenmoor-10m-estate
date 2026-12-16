# Gulf1Hull Document

Every change to a gulf1hull document is written to the audit table with the user id and a timestamp.
Every change to a gulf1hull document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| priority | int | 3 |

Owner: Claims team.
