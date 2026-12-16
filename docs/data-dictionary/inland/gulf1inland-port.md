# Gulf1Inland Port

The gulf1inland port is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1inland port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| inland ref | str | 16 |
| peril code | code | 4 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |

Owner: Operations team.
