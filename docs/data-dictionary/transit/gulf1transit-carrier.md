# Gulf1Transit Carrier

Every change to a gulf1transit carrier is written to the audit table with the user id and a timestamp.
The gulf1transit carrier is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| voyage ref | str | 16 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Operations team.
