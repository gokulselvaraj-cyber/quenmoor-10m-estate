# Gulf Broker Limit

Every change to a gulf broker limit is written to the audit table with the user id and a timestamp.
The gulf broker limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| created by | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| priority | int | 3 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |

Owner: Underwriting team.
