# Baltic1Broker Certificate

The baltic1broker certificate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1broker certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| status code | code | 3 |
| remarks | str | 120 |
| settlement date | date | 8 |

Owner: Claims team.
