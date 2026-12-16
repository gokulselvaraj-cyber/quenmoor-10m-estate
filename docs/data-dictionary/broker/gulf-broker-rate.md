# Gulf Broker Rate

Underwriting authority limits apply to the gulf broker rate; amounts above the limit go to a referral queue.
The gulf broker rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| created ts | ts | 26 |
| contact email | str | 80 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| priority | int | 3 |
| net amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
