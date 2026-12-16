# Project Vessel

The project vessel is created when the broker binds cover and is closed once the final settlement is posted.
The project vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 12 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| port of loading | str | 5 |
| quantity | int | 9 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| created by | str | 12 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
