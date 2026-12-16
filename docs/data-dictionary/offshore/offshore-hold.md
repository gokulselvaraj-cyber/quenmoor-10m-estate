# Offshore Hold

Every change to a offshore hold is written to the audit table with the user id and a timestamp.
Every change to a offshore hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| offshore ref | str | 10 |
| gross amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| settlement date | date | 8 |

Owner: Underwriting team.
