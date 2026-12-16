# Levant2Project Voyage

Every change to a levant2project voyage is written to the audit table with the user id and a timestamp.
Every change to a levant2project voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| project ref | str | 16 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |

Owner: Operations team.
