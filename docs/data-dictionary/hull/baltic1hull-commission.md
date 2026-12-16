# Baltic1Hull Commission

Underwriting authority limits apply to the baltic1hull commission; amounts above the limit go to a referral queue.
The baltic1hull commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 16 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| contact email | str | 80 |
| port of loading | str | 5 |
| priority | int | 3 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| created by | str | 12 |

Owner: Operations team.
