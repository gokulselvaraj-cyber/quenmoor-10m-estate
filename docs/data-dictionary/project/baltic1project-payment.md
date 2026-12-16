# Baltic1Project Payment

Underwriting authority limits apply to the baltic1project payment; amounts above the limit go to a referral queue.
The baltic1project payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| project ref | str | 10 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| country code | code | 2 |
| settlement date | date | 8 |
| created by | str | 12 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Underwriting team.
