# Apac1Broker Coverage

Underwriting authority limits apply to the apac1broker coverage; amounts above the limit go to a referral queue.
The apac1broker coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 16 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Operations team.
