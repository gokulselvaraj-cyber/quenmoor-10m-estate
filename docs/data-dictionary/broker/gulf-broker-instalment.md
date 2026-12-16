# Gulf Broker Instalment

Every change to a gulf broker instalment is written to the audit table with the user id and a timestamp.
The gulf broker instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| status code | code | 3 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| created ts | ts | 26 |
| created by | str | 12 |
| voyage ref | str | 16 |
| tax amount | dec | 13 |
| remarks | str | 120 |

Owner: Operations team.
