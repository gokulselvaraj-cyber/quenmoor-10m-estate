# Nordic Broker Vessel

Every change to a nordic broker vessel is written to the audit table with the user id and a timestamp.
The nordic broker vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| currency code | code | 3 |
| created by | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| net amount | dec | 15 |
| effective date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Operations team.
