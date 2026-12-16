# Nordic Broker Payment

Underwriting authority limits apply to the nordic broker payment; amounts above the limit go to a referral queue.
The nordic broker payment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 16 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| created by | str | 12 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| tax amount | dec | 13 |

Owner: Operations team.
