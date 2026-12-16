# Nordic Broker Commission

Every change to a nordic broker commission is written to the audit table with the user id and a timestamp.
The nordic broker commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| broker ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| line count | int | 5 |
| gross amount | dec | 15 |
| vessel name | str | 40 |

Owner: Operations team.
