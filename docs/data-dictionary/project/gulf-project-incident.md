# Gulf Project Incident

The gulf project incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf project incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| project ref | str | 12 |
| approved flag | bool | 1 |
| created by | str | 12 |
| status code | code | 3 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| tax amount | dec | 13 |

Owner: Finance team.
