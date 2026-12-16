# Gulf1Liability Coverage

The gulf1liability coverage is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf1liability coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 16 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Operations team.
