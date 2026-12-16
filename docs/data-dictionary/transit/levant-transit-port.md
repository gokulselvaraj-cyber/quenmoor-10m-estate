# Levant Transit Port

The levant transit port is created when the broker binds cover and is closed once the final settlement is posted.
The levant transit port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| priority | int | 3 |
| settlement date | date | 8 |
| broker ref | str | 14 |
| remarks | str | 120 |

Owner: Claims team.
